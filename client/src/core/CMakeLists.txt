add_library(game_core STATIC startup.cpp)
target_include_directories(game_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
set_target_properties(game_core PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)
