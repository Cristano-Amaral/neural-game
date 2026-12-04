#include "scene_mesh.hpp"

#include <iostream>

int main()
{
    using namespace neural_game::platform;
    static_assert(sizeof(Vertex) == 6 * sizeof(float));
    const auto meshes = make_scene_meshes();
    const std::array<std::size_t, 3> expected{6, 36, 288};
    for (std::size_t m = 0; m < meshes.size(); ++m) {
        const auto& mesh = meshes[m];
        if (mesh.size() != expected[m]) {
            std::cerr << "Unexpected vertex count for mesh " << m << '\n';
            return 1;
        }
        for (std::size_t i = 0; i < mesh.size(); i += 3) {
            const auto a = mesh[i].position, b = mesh[i+1].position, c = mesh[i+2].position;
            const Point u{b.x-a.x, b.y-a.y, b.z-a.z}, v{c.x-a.x, c.y-a.y, c.z-a.z};
            const Point cross{u.y*v.z-u.z*v.y, u.z*v.x-u.x*v.z, u.x*v.y-u.y*v.x};
            if (!(cross.x*cross.x + cross.y*cross.y + cross.z*cross.z > 0.000001f)) {
                std::cerr << "Degenerate triangle in mesh " << m << '\n';
                return 1;
            }
        }
    }
}
