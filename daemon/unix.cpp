#include "daemon/unix.hpp"

#include <cerrno>
#include <cstring>
#include <sys/wait.h>
#include <unistd>
#include <vector>

int runProcess(const Process& process) {
    std::vector<char*> arguments;
    arguments.reserve(process.get_args().size() + 2);

    arguments.push_back(const_cast<char*>(process.get_command().c_str()));
    for (const std::string& arg : process.get_args()) {
        arguments.push_back(const_cast<char*>(arg.c_str()));
    }
    arguments.push_back(nullptr);

    const pid_t pid = fork();
    if (pid < 0) {
        return errno;
    }
    if (pid == 0) {
        execvp(process.get_command().c_str(), arguments.data());
        _exit(127);
    }

    int status = 0;
    if (waitpid(pid, &status, 0) < 0) {
        return errno;
    }
    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }
    return 1;
}