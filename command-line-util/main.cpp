#include "toml.hpp"
#include <iostream>
#include <filesystem>
#include <string>
#include <vector>
#include <format>
#include <fstream>
#include <functional>
#include <map>
#include <cstdlib>

int mkproc(std::vector<std::string> args) {
    std::map<std::string, std::string> process = {};
    auto toml;
#ifdef _WIN32
    std::filesystem::path disabled = std::format("{}\\disabled\\", std::getenv("TIMESTART_INSTALLATION"));
#else
    std::filesystem::path disabled = std::format("{}/disabled/", std::getenv("TIMESTART_INSTALLATION"));
#endif
    std::string previous; // Required for mapping 
    for(std::string arg : args) {
        if(arg == "--*" || arg == "-*") {
            previous = arg;
        } else {
            process[previous] = arg;
        }
    }
    
}

std::vector<std::string> args = ["mkproc", "help", "enable", "disable","list"];
std::vector<std::function<int(std::vector<std::string>)>> fns = {mkproc};

int main(int argc, char* argv[]) {
    if(argv == nullptr) {
        std::cerr << "timestart: Requires an argument. See timestart help for help." << std::endl;
        return 1;
    } else if()
}
