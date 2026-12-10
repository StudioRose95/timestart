cmake_minimum_required(VERSION 3.20)
project(timestart VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(PACK "Defines if uses cpack in this build or not." ON)
set(BUILD_ONLY "All" CACHE STRING "Builds only an part of timestart, Defaults all. Can be Daemon, CLU or All." )
option(BFS "Build from source option, following the instructions of the README.md" OFF)

# 4. Descarga e integración de toml11
include(FetchContent)
FetchContent_Declare(
    toml11
    GIT_REPOSITORY https://github.com/ToruNiina/toml11
    GIT_TAG        v4.4.0
)
FetchContent_MakeAvailable(toml11)
# Uses now an option, with -D. common always build. Set packaging with PACK=ON or OFF
add_subdirectory(common)
if(BUILD_ONLY STREQUAL "All")
    add_subdirectory(command-line-util)
    add_subdirectory(daemon)
elseif(BUILD_ONLY STREQUAL "CLU")
    add_subdirectory(command-line-util)
elseif(BUILD_ONLY STREQUAL "Daemon")
    add_subdirectory(daemon)
elseif(BUILD_ONLY STREQUAL "Tests")
    add_subdirectory(tests)
else()
    message(FATAL_ERROR "BUILD_ONLY must be All, CLU or Daemon")
endif()
# 6. Configuración de CPack (Empaquetado multi-sistema)
if(PACK OR BFS)
    add_subdirectory(packaging)
    include(CPack)
endif()

