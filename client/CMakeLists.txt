add_subdirectory(src/platform)

add_executable(game_client src/main.cpp)
target_link_libraries(game_client PRIVATE game_core game_platform)
set_target_properties(game_client PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)
