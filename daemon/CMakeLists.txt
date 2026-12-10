if(WIN32)
    add_executable(timestart-daemon
        main.cpp
        time.cpp
        daemon.cpp
        process.cpp
        windows.cpp
    )
elseif(APPLE)
    add_executable(timestart-daemon
        main.cpp
        time.cpp
        daemon.cpp
        process.cpp
        unix.cpp
    )
elseif(UNIX)
    add_executable(timestart-daemon
        main.cpp
        time.cpp
        daemon.cpp
        process.cpp
        unix.cpp
    )
endif()

target_link_libraries(timestart-daemon PRIVATE timestart_core::timestart_core)