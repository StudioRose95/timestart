#include "daemon/process.hpp"

#include <utility>

Process::Process(std::string command, std::vector<std::string> args)
    : command_(std::move(command)), args_(std::move(args)) {}

const std::string& Process::get_command() const {
    return command_;
}

const std::vector<std::string>& Process::get_args() const {
    return args_;
}