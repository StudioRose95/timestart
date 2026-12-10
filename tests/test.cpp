#include <iostream>
#include "toml.hpp"

int main() {
    std::cout << toml::license_notice() << std::endl;
    return 0;
}