cmake_minimum_required(VERSION 3.10)
project(amurensis)

message(STATUS "==== Amurensis ====")

if(CMAKE_CONFIGURATION_TYPES)
    set(CONFIG_DIR "$<CONFIG>")
else()
    if(NOT CMAKE_BUILD_TYPE)
        set(CMAKE_BUILD_TYPE "Debug")
    endif()

    set(CONFIG_DIR "${CMAKE_BUILD_TYPE}")
endif()


add_subdirectory(src/iriberri)
add_subdirectory(src/game)
