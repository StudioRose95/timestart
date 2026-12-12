add_executable(timestart
    main.cpp
    mkproc.cpp
    enable.cpp
    disable.cpp
)

target_include_directories(timestart PRIVATE "${PROJECT_SOURCE_DIR}/include")
target_link_libraries(timestart PRIVATE toml11::toml11)