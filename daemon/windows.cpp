#include "daemon/windows.hpp"

#include "process.hpp"
#include <vector>

int runProcess(const Process& process) {
    std::vector<char*> arguments;
    arguments.reserve(process.get_args().size() + 2);
    arguments.push_back(const_cast<char*>(process.get_command().c_str()));
    for (const std::string& arg : process.get_args()) {
        arguments.push_back(const_cast<char*>(arg.c_str()));
    }
    arguments.push_back(nullptr);
    return _spawnv(_P_WAIT, process.get_command().c_str(), arguments.data());
}