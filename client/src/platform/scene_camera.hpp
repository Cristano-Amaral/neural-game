#pragma once

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/trigonometric.hpp>

#include <cstdint>
#include <optional>

namespace neural_game::platform {

struct SceneCamera {
    glm::vec3 position{-5.0f, 5.0f, -8.0f};
    glm::vec3 target{0.0f, 0.55f, 0.0f};
    glm::vec3 up{0.0f, 1.0f, 0.0f};
    float vertical_fov = glm::radians(42.0f);
    float near_plane = 0.1f;
    float far_plane = 50.0f;

    std::optional<glm::mat4> view_projection(std::uint32_t width, std::uint32_t height) const
    {
        if (width == 0 || height == 0) {
            return std::nullopt;
        }
        const float aspect = static_cast<float>(width) / static_cast<float>(height);
        return glm::perspectiveRH_ZO(vertical_fov, aspect, near_plane, far_plane)
             * glm::lookAtRH(position, target, up);
    }
};

}
