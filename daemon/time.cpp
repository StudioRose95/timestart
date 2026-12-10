#include "daemon/time.hpp"

#include <ctime>
#include <iomanip>
#include <sstream>

static std::tm local_now() {
    const std::time_t now = std::time(nullptr);
    std::tm result{};
#if defined(_WIN32)
    localtime_s(&result, &now);
#else
    localtime_r(&now, &result);
#endif
    return result;
}

std::string hour() {
    const std::tm now = local_now();
    std::ostringstream output;
    output << std::put_time(&now, "%H:%M:%S");
    return output.str();
}

std::string date() {
    const std::tm now = local_now();
    std::ostringstream output;
    output << std::put_time(&now, "%d/%m/%Y");
    return output.str();
}
}