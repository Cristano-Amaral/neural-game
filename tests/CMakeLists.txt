add_executable(sdl_gpu_link_check sdl_gpu_link_check.cpp)
target_link_libraries(sdl_gpu_link_check PRIVATE SDL3::SDL3-static)

add_executable(glm_math_test glm_math_test.cpp)
target_link_libraries(glm_math_test PRIVATE glm::glm)

foreach(target IN ITEMS sdl_gpu_link_check glm_math_test)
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
