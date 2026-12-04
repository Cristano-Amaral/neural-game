set(program_files_x86 "ProgramFiles(x86)")
find_program(NEURAL_GAME_DXC NAMES dxc
    HINTS "$ENV{${program_files_x86}}/Windows Kits/10/bin/${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}/x64"
    REQUIRED)
set(scene_shaders "${CMAKE_CURRENT_SOURCE_DIR}/shaders/scene.hlsl")
set(shader_dir "${CMAKE_CURRENT_BINARY_DIR}/shaders")
function(compile_scene_shader name profile entry)
    add_custom_command(
        OUTPUT "${shader_dir}/${name}.hpp"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${shader_dir}"
        COMMAND "${NEURAL_GAME_DXC}" -T "${profile}" -E "${entry}"
                -Fh "${shader_dir}/${name}.hpp" -Vn "${name}" "${scene_shaders}"
        DEPENDS "${scene_shaders}" "${NEURAL_GAME_DXC}"
        VERBATIM)
endfunction()
compile_scene_shader(scene_vs vs_6_0 vertex_main)
compile_scene_shader(scene_ps ps_6_0 fragment_main)

add_library(game_platform STATIC sdl_platform.cpp scene_gpu.cpp
    "${shader_dir}/scene_vs.hpp" "${shader_dir}/scene_ps.hpp")
target_include_directories(game_platform PRIVATE "${shader_dir}")
target_include_directories(game_platform PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(game_platform PRIVATE SDL3::SDL3-static game_core glm::glm)
set_target_properties(game_platform PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)
