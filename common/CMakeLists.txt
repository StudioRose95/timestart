add_library(timestart_core STATIC
    functions.cpp
)

add_library(timestart_core::timestart_core ALIAS timestart_core)

target_include_directories(timestart_core PUBLIC "${PROJECT_SOURCE_DIR}/include")
target_link_libraries(timestart_core PUBLIC toml11::toml11)
