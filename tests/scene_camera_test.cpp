#include "scene_camera.hpp"

#include <glm/geometric.hpp>

#include <cmath>
#include <iostream>

int main()
{
    using neural_game::platform::SceneCamera;
    const SceneCamera camera;
    const auto wide = camera.view_projection(1600, 800);
    const auto square = camera.view_projection(800, 800);
    if (!wide || !square || camera.view_projection(0, 800) ||
        camera.view_projection(800, 0) || camera.view_projection(0, 0)) {
        std::cerr << "Invalid drawable handling\n";
        return 1;
    }
    const glm::vec3 forward = glm::normalize(camera.target - camera.position);
    const glm::vec3 right = glm::normalize(glm::cross(forward, camera.up));
    const auto project = [&](const glm::mat4& matrix, float distance, float offset) {
        const auto clip = matrix * glm::vec4(camera.position + forward * distance + right * offset, 1);
        return glm::vec3(clip) / clip.w;
    };
    const auto check = [](const char* label, float actual, float expected) {
        constexpr float tolerance = 0.0001f;
        if (std::abs(actual - expected) <= tolerance) return true;
        std::cerr << label << ": expected " << expected << ", got " << actual << '\n';
        return false;
    };
    const auto axis = project(*wide, 3, 0);
    const float near_x = project(*wide, 3, 1).x;
    const float far_x = project(*wide, 6, 1).x;
    return check("axis x", axis.x, 0) &&
           check("axis y", axis.y, 0) &&
           check("near depth", project(*wide, camera.near_plane, 0).z, 0) &&
           check("far depth", project(*wide, camera.far_plane, 0).z, 1) &&
           check("perspective scale", near_x, 1.0f / (6.0f * std::tan(camera.vertical_fov / 2))) &&
           check("distance ratio", far_x, near_x / 2) &&
           check("aspect ratio", project(*square, 3, 1).x, near_x * 2) ? 0 : 1;
}
