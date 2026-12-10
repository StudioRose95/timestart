#include <vector>
#include <string>

class Process {
public:
    Process() = default;
    Process(std::string command, std::vector<std::string> args);

    const std::string& get_command() const;
    const std::vector<std::string>& get_args() const;

private:
    std::string command_;
    std::vector<std::string> args_;
};