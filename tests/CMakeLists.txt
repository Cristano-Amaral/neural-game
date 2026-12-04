add_executable(sdl_gpu_link_check sdl_gpu_link_check.cpp)
target_link_libraries(sdl_gpu_link_check PRIVATE SDL3::SDL3-static)

add_executable(glm_math_test glm_math_test.cpp)
target_link_libraries(glm_math_test PRIVATE glm::glm)

add_executable(frame_delta_test frame_delta_test.cpp)
target_link_libraries(frame_delta_test PRIVATE game_core)
add_test(NAME frame_delta_test COMMAND frame_delta_test)
set_tests_properties(frame_delta_test PROPERTIES TIMEOUT 10)

add_executable(scene_mesh_test scene_mesh_test.cpp)
target_include_directories(scene_mesh_test PRIVATE "${PROJECT_SOURCE_DIR}/client/src/platform")
add_test(NAME scene_mesh_test COMMAND scene_mesh_test)
set_tests_properties(scene_mesh_test PROPERTIES TIMEOUT 10)

add_executable(scene_camera_test scene_camera_test.cpp)
target_include_directories(scene_camera_test PRIVATE "${PROJECT_SOURCE_DIR}/client/src/platform")
target_link_libraries(scene_camera_test PRIVATE glm::glm)
add_test(NAME scene_camera_test COMMAND scene_camera_test)
set_tests_properties(scene_camera_test PROPERTIES TIMEOUT 10)

foreach(target IN ITEMS sdl_gpu_link_check glm_math_test frame_delta_test scene_mesh_test scene_camera_test)
    set_target_properties(${target} PROPERTIES
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED YES
        CXX_EXTENSIONS NO
    )
endforeach()

# Keep a link map as auditable evidence of the resolved SDL GPU symbol.
if(MSVC)
    target_link_options(sdl_gpu_link_check PRIVATE
        "/MAP:$<TARGET_FILE_DIR:sdl_gpu_link_check>/sdl_gpu_link_check.map")
endif()

add_test(NAME sdl_gpu_link_check COMMAND sdl_gpu_link_check)
add_test(NAME glm_math_test COMMAND glm_math_test)
set_tests_properties(sdl_gpu_link_check glm_math_test PROPERTIES TIMEOUT 10)

add_test(NAME game_client_smoke
    COMMAND "${CMAKE_COMMAND}"
        "-DCLIENT_EXECUTABLE=$<TARGET_FILE:game_client>"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/game_client_smoke.cmake"
)
set_tests_properties(game_client_smoke PROPERTIES TIMEOUT 10)
