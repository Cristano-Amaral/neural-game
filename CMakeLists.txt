cmake_minimum_required(VERSION 3.28)

project(NeuralGame LANGUAGES C CXX)

include(CTest)
include(cmake/Dependencies.cmake)

add_subdirectory(client)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
