#include "daemon/time.hpp"
#include <string>
#include "daemon/daemon.hpp"
#include <iostream>

#ifdef __APPLE__
    #include <TargetConditionals.h>
    inline constexpr bool is_uncompatible = (TARGET_OS_IPHONE != 0);
#elif defined(__ANDROID__)
    inline constexpr bool is_uncompatible = true;
#else
    inline constexpr bool is_uncompatible = false;
    
#endif

int main(int argc, char* argv[]) {
    int errors = 0; // Defining errors var, for secure; with this the program stop when this need, not previous that, and the system knows all of the errors on the running of the program.
    if(is_uncompatible) {
        std::cerr << "Error: the system not are supported today... Try in the next update!" << std::endl;
        return 1;
    }
    errors += setup(); // Sum errors var the returned int by setup().
    while(true) {
        int loopErrors = loop();
        if (loopErrors<= -1) {
            return errors+2; // Exit on critical error.
        } else {
            errors += loopErrors; // Sum errors on this loop. 
        }
    }
}