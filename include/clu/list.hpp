#include <filesystem>
#include <iostream>
#include <cstdlib>
#include <vector>
#include <string>

inline int list(std::vector<std::string>) {
    std::cout << "Listing disabled process:" << std::endl;
    for (const auto& entry : std::filesystem::directory_iterator(std::filesystem::path(std::getenv("TIMESTART_INSTALLATION")) / "disabled")) {
        if(entry.path().filename() == "*.timestart") {
            std::cout << entry.path().filename() << std::endl;
        }
    }
    std::cout << std::endl << "Listing enabled process:" << std::endl;
    for (const auto& entry : std::filesystem::directory_iterator(std::filesystem::path(std::getenv("TIMESTART_INSTALLATION")) / "enabled")) {
        if(entry.path().filename() == "*.timestart") {
            std::cout << entry.path().filename() << std::endl;
        }
    }
    std::cout << std::endl;
    return 0;
}