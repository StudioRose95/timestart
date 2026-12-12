#include "clu/mkproc.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace {

void add_value(std::vector<std::string>& args, size_t& index,
               const std::string& option, std::string& value) {
    if (option != "-n" && option != "--name" &&
        option != "-c" && option != "--command" &&
        option != "-u" && option != "--user" &&
        option != "-h" && option != "--hour" &&
        option != "-d" && option != "--date") {
        return;
    }

    if (index + 1 >= args.size()) {
        throw std::runtime_error("missing value for " + option);
    }

    value = args[++index];
}

} // namespace

int mkproc(std::vector<std::string> args) {
    std::string name;
    std::string command;
    std::string user;
    std::string hour;
    std::string date;
    toml::array requires;

    try {
        for (size_t i = 0; i < args.size(); ++i) {
            if (args[i] == "-n" || args[i] == "--name") {
                add_value(args, i, args[i], name);
            } else if (args[i] == "-c" || args[i] == "--command") {
                add_value(args, i, args[i], command);
            } else if (args[i] == "-u" || args[i] == "--user") {
                add_value(args, i, args[i], user);
            } else if (args[i] == "-h" || args[i] == "--hour") {
                add_value(args, i, args[i], hour);
            } else if (args[i] == "-d" || args[i] == "--date") {
                add_value(args, i, args[i], date);
            } else if (args[i] == "-r" || args[i] == "--requires") {
                if (i + 1 >= args.size()) {
                    throw std::runtime_error("missing value for " + args[i]);
                }
                requires.push_back(args[++i]);
            }
        }
    } catch (const std::exception& error) {
        std::cerr << "Error creating process: " << error.what() << '\n';
        return 1;
    }

    if (name.empty()) {
        std::cout << "Process name: ";
        std::getline(std::cin, name);
    }
    if (command.empty()) {
        std::cout << "Process command: ";
        std::getline(std::cin, command);
    }
    if (name.empty() || command.empty()) {
        std::cerr << "Error creating process: name and command are required\n";
        return 1;
    }

    const char* installation = std::getenv("TIMESTART_INSTALLATION");
    if (installation == nullptr) {
        std::cerr << "Error creating process: TIMESTART_INSTALLATION is not set\n";
        return 1;
    }

    std::filesystem::path disabled =
        std::filesystem::path(installation) / "disabled";
    std::error_code ec;
    std::filesystem::create_directories(disabled, ec);
    if (ec) {
        std::cerr << "Error creating process: " << ec.message() << '\n';
        return ec.value();
    }

    toml::table table{
        {"disabled", true},
        {"metadata", toml::table{
            {"name", name},
            {"description", ""}
        }},
        {"process", toml::table{
            {"name", name},
            {"command", command},
            {"user", user},
            {"hour", hour}
        }},
        {"schedule", toml::table{
            {"date", date},
            {"time", hour}
        }},
        {"requires", requires}
    };

    const std::filesystem::path destination = disabled / (name + ".toml");
    std::ofstream file(destination);
    if (!file) {
        std::cerr << "Error creating process: cannot open " << destination << '\n';
        return 1;
    }

    file << toml::format(table);
    if (!file) {
        std::cerr << "Error creating process: cannot write " << destination << '\n';
        return 1;
    }

    std::cout << "Saving process " << name << " to " << destination << '\n';
    return 0;
}
