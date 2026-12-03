#include <glm/glm.hpp>

#include <cmath>
#include <iostream>

int main()
{
    const glm::vec3 a{1.0f, 2.0f, 3.0f};
    const glm::vec3 b{4.0f, 5.0f, 6.0f};
    const float dot = glm::dot(a, b);
    const glm::vec3 cross = glm::cross(a, b);
    constexpr float tolerance = 0.00001f;

    if (!std::isfinite(dot) || std::abs(dot - 32.0f) > tolerance ||
        !std::isfinite(cross.x) || std::abs(cross.x + 3.0f) > tolerance ||
        !std::isfinite(cross.y) || std::abs(cross.y - 6.0f) > tolerance ||
        !std::isfinite(cross.z) || std::abs(cross.z + 3.0f) > tolerance) {
        std::cerr << "GLM: unexpected dot or cross product\n";
        return 1;
    }

    std::cout << "GLM: dot=32; cross=(-3,6,-3)\n";
    return 0;
}
