#include "clu/enable.hpp"
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <vector>

int enable(std::vector<std::string> args) {
    if (args.empty()) {
        std::cerr << "Error occurred while enabling process: missing process name" << std::endl;
        return 1;
    }

    const char* installation = getenv("TIMESTART_INSTALLATION");
    if (installation == nullptr) {
        std::cerr << "Error occurred while enabling process: TIMESTART_INSTALLATION is not set" << std::endl;
        return 1;
    }

    std::filesystem::path disabled = std::filesystem::path(installation) / "disabled" / (args[0] + ".toml");
    std::filesystem::path enabled = std::filesystem::path(installation) / "enabled" / (args[0] + ".toml");

    std::error_code ec;
    std::filesystem::create_directories(enabled.parent_path(), ec);
    if (ec) {
        std::cerr << "Error occurred while enabling process: " << ec.message() << std::endl;
        return ec.value();
    }

    if (!std::filesystem::exists(disabled, ec) || ec) {
        std::cerr << "Error occurred while enabling process: process configuration not found: "
                  << disabled << std::endl;
        return ec ? ec.value() : 1;
    }

    std::filesystem::rename(disabled, enabled, ec);
    if (ec) {
        std::cerr << "Error occurred while enabling process: " << ec.message() << std::endl;
        return ec.value();
    }

    return 0;
}