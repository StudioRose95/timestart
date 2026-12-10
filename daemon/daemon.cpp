#include "daemon/daemon.hpp"
#include "daemon/process.hpp"
#include "toml.hpp"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#ifdef _WIN32
    #include "daemon/windows.hpp"
#elif defined(__unix__)
    #include "daemon/unix.hpp"
#endif

namespace {

namespace fs = std::filesystem;

fs::path enabled_directory;
fs::path disabled_directory;
std::unordered_map<std::string, std::string> last_run_by_task;

fs::path process_directory() {
    if (const char* configured = std::getenv("TIMESTART_PROCESS"); configured != nullptr) {
        return fs::path(configured);
    }
#if defined(_WIN32)
    if (const char* app_data = std::getenv("APPDATA"); app_data != nullptr) {
        return fs::path(app_data) / "timestart" / "processes";
    }
#elif defined(__APPLE__)
    if (const char* home = std::getenv("HOME"); home != nullptr) {
        return fs::path(home) / "Library" / "Application Support" / "timestart" / "processes";
    }
#else
    if (const char* xdg_data = std::getenv("XDG_DATA_HOME"); xdg_data != nullptr) {
        return fs::path(xdg_data) / "timestart" / "processes";
    }
    if (const char* home = std::getenv("HOME"); home != nullptr) {
        return fs::path(home) / ".local" / "share" / "timestart" / "processes";
    }
#endif
    return fs::temp_directory_path() / "timestart" / "processes";
}

std::string string_value(const toml::table& table, const std::string& section,
                         const std::string& key, const std::string& fallback = "") {
    if (table.contains(key)) {
        try {
            return toml::find_or<std::string>(table, key, fallback);
        } catch (...) {
            return fallback;
        }
    }
    if (table.contains(section)) {
        const toml::node& node = table.at(section);
        if (node.is_table()) {
            const toml::table& nested = node.as_table();
            if (nested.contains(key)) {
                try {
                    return toml::find_or<std::string>(nested, key, fallback);
                } catch (...) {
                    return fallback;
                }
            }
        }
    }
    return fallback;
}

bool bool_value(const toml::table& table, const std::string& key, bool fallback) {
    if (!table.contains(key)) {
        return fallback;
    }
    try {
        return toml::find_or<bool>(table, key, fallback);
    } catch (...) {
        return fallback;
    }
}

std::tm local_now() {
    const std::time_t now = std::time(nullptr);
    std::tm result{};
#if defined(_WIN32)
    localtime_s(&result, &now);
#else
    localtime_r(&now, &result);
#endif
    return result;
}

bool parse_date(const std::string& date, int& year, int& month, int& day) {
    return std::sscanf(date.c_str(), "%d-%d-%d", &year, &month, &day) == 3;
}

bool parse_time(const std::string& time, int& hour, int& minute, int& second) {
    second = 0;
    return std::sscanf(time.c_str(), "%d:%d:%d", &hour, &minute, &second) >= 2;
}

bool schedule_is_due(const std::string& date, const std::string& time) {
    const std::tm now = local_now();
    if (date.empty() && time.empty()) {
        return true;
    }

    if (!date.empty()) {
        int year = 0, month = 0, day = 0;
        if (!parse_date(date, year, month, day)) {
            return false;
        }
        if (now.tm_year + 1900 != year ||
            now.tm_mon + 1 != month ||
            now.tm_mday != day) {
            return false;
        }
    }

    if (!time.empty()) {
        int hour = 0, minute = 0, second = 0;
        if (!parse_time(time, hour, minute, second)) {
            return false;
        }
        if (now.tm_hour != hour || now.tm_min != minute) {
            return false;
        }
    }
    return true;
}

} // namespace

int setup() {
    enabled_directory = process_directory() / "enabled";
    disabled_directory = process_directory() / "disabled";
    std::error_code error;
    fs::create_directories(enabled_directory, error);
    if (error) {
        std::fprintf(stderr, "timestart: cannot create %s: %s\n",
                     enabled_directory.string().c_str(), error.message().c_str());
        return 1;
    }
    fs::create_directories(disabled_directory, error);
    if (error) {
        std::fprintf(stderr, "timestart: cannot create %s: %s\n",
                     disabled_directory.string().c_str(), error.message().c_str());
        return 1;
    }
    return 0;
}

int loop() {
    int errors = 0;
    std::error_code error;

    for (const fs::directory_entry& entry :
         fs::directory_iterator(enabled_directory, error)) {
        if (error || !entry.is_regular_file(error) || entry.path().extension() != ".toml") {
            error.clear();
            continue;
        }

        try {
            const toml::table task = toml::parse(entry.path().string());
            const std::string name = string_value(task, "process", "name", entry.path().stem().string());
            const std::string command = string_value(task, "process", "command");
            if (command.empty()) {
                std::fprintf(stderr, "timestart: task '%s' has no command\n", name.c_str());
                ++errors;
                continue;
            }

            const std::string date = string_value(task, "schedule", "date");
            const std::string time = string_value(task, "schedule", "time");
            const bool repeat = bool_value(task, "repeat", false);
            if (!schedule_is_due(date, time)) {
                continue;
            }

            const std::tm now = local_now();
            char minute[32];
            std::snprintf(minute, sizeof(minute), "%04d-%02d-%02dT%02d:%02d",
                          now.tm_year + 1900, now.tm_mon + 1, now.tm_mday,
                          now.tm_hour, now.tm_min);
            const std::string task_key = entry.path().string();
            if (last_run_by_task[task_key] == minute) {
                continue;
            }
            last_run_by_task[task_key] = minute;

            std::vector<std::string> arguments;
            if (task.contains("args")) {
                const toml::node& args_node = task.at("args");
                if (args_node.is_array()) {
                    for (const toml::node& arg : args_node.as_array()) {
                        if (arg.is_string()) {
                            arguments.push_back(arg.as_string().str);
                        }
                    }
                }
            }

            Process process(command, std::move(arguments));
#if defined(_WIN32)
            const int result = runProcess(process);
#elif defined(__unix__)
            const int result = runProcess(process);
#else
            const int result = 1;
#endif
            if (result != 0) {
                std::fprintf(stderr, "timestart: task '%s' exited with code %d\n",
                             name.c_str(), result);
                ++errors;
            }

            if (!repeat) {
                fs::rename(entry.path(), disabled_directory / entry.path().filename(), error);
                if (error) {
                    std::fprintf(stderr, "timestart: cannot disable task '%s': %s\n",
                                 name.c_str(), error.message().c_str());
                    ++errors;
                    error.clear();
                }
            }
        } catch (const std::exception& exception) {
            std::fprintf(stderr, "timestart: cannot read '%s': %s\n",
                         entry.path().string().c_str(), exception.what());
            ++errors;
        }
    }

    std::this_thread::sleep_for(std::chrono::seconds(1));
    return errors;
}