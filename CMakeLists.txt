cmake_minimum_required(VERSION 3.28)

project(NeuralGame LANGUAGES CXX)

option(NEURAL_GAME_BUILD_CLIENT "Build the SDL client and dependency checks" ON)
include(CTest)

add_subdirectory(client/src/core)

if(NEURAL_GAME_BUILD_CLIENT)
    enable_language(C)
    include(cmake/Dependencies.cmake)
    add_subdirectory(client)
    if(BUILD_TESTING)
        add_subdirectory(tests)
    endif()
endif()
