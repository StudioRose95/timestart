#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include "clu/help.hpp"
#include "clu/mkproc.hpp"
#include "clu/enable.hpp"
#include "clu/disable.hpp"
#include "clu/list.hpp"

std::vector<std::string> args = {"mkproc", "help", "enable", "disable", "list"};
std::vector<std::function<int(std::vector<std::string>)>> fns = {mkproc, help, enable, disable, list};

int main(int argc, char* argv[]) {
    if (argv == nullptr) {
        std::cerr << "timestart: Requires an argument. See timestart help for help." << std::endl;
        return 1;
    }

    if (argc > 1) {
        std::vector<std::string> fnArgs(argv + 2, argv + argc);
        for (size_t i = 0; i < fns.size(); ++i) {
            if (argv[1] == args[i]) {
                return fns[i](fnArgs);
            }
        }
    }

    std::cerr << "timestart: Requires a valid argument. See timestart help for help." << std::endl;
    return 1;
}
