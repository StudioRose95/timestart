#include "clu/disable.hpp"
#include <filesystem>
#include <iostream>
#include <cstdlib>
#include <vector>

int disable(std::vector<std::string> args) {
    std::cout << "Disabling process..." << std::endl;

    if (args.empty()) {
        std::cerr << "Error occurred while disabling process: missing process name" << std::endl;
        return 1;
    }

    const char* installation = getenv("TIMESTART_INSTALLATION");
    if (installation == nullptr) {
        std::cerr << "Error occurred while disabling process: TIMESTART_INSTALLATION is not set" << std::endl;
        return 1;
    }

    std::filesystem::path enabled = std::filesystem::path(installation) / "enabled" / (args[0] + ".toml");
    std::filesystem::path disabled = std::filesystem::path(installation) / "disabled" / (args[0] + ".toml");

    std::error_code ec;
    std::filesystem::create_directories(disabled.parent_path(), ec);
    if (ec) {
        std::cerr << "Error occurred while disabling process: " << ec.message() << std::endl;
        return ec.value();
    }

    if (!std::filesystem::exists(enabled, ec) || ec) {
        std::cerr << "Error occurred while disabling process: process configuration not found: "
                  << enabled << std::endl;
        return ec ? ec.value() : 1;
    }

    std::filesystem::rename(enabled, disabled, ec);
    if (ec) {
        std::cerr << "Error occurred while disabling process: " << ec.message() << std::endl;
        return ec.value();
    }
    return 0;
}