add_library(game_platform STATIC sdl_platform.cpp)
target_include_directories(game_platform PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(game_platform PRIVATE SDL3::SDL3-static game_core)
set_target_properties(game_platform PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)
