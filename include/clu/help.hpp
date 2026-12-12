#include <iostream>
#include <string>
#include <vector>

std::string helpText = R"(
timestart - A simple process manager for Linux and Windows.
Usage:
    timestart <command> [options]
mkproc:
    Create a new process configuration.
    Options:
        -n, --name <name>          Name of the process.
        -c, --command <command>    Command to execute. If command haves more an argument, is recommended that you envolve command in double commils, how \"cli arg1 arg2 --flag arg3 -f2 arg4\".
        -u, --user <user>          User to run the process as.
        -h, --hour <hour>          Hour to run the process (0-23).
        -d, --date <date>          Date to run the process (YYYY-MM-DD).
        -r, --requires <process>   Process that this process depends on. Needs to stay at the final of command. Latest that, pus the required process.}, splitted by an epace.

help:
    Display this help message.

enable:
    Enable a process configuration.

disable:
    Disable a process configuration.

list:
    List all process configurations.


)";

inline int help(std::vector<std::string>) {
    std::cout << helpText << std::endl;
    return 0;
}