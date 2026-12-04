#pragma once

#include <array>
#include <cmath>
#include <vector>

namespace neural_game::platform {

struct Point { float x, y, z; };
struct Vertex { Point position, color; };
using Mesh = std::vector<Vertex>;

inline void triangle(Mesh& mesh, Point a, Point b, Point c, Point color)
{
    mesh.insert(mesh.end(), {{a, color}, {b, color}, {c, color}});
}

inline void quad(Mesh& mesh, Point a, Point b, Point c, Point d, Point color)
{
    triangle(mesh, a, b, c, color);
    triangle(mesh, a, c, d, color);
}

// Draw floor, near cube, then far cylinder. Culling is disabled.
inline std::array<Mesh, 3> make_scene_meshes()
{
    std::array<Mesh, 3> meshes;
    auto& [floor, cube, cylinder] = meshes;
    quad(floor, {-3,0,-2}, {-3,0,2}, {3,0,2}, {3,0,-2}, {0.31f,0.48f,0.40f});

    constexpr float l = -1.45f, r = -0.15f, n = -1.1f, f = 0.2f, h = 1.3f;
    const Point a{l,0,n}, b{r,0,n}, c{r,0,f}, d{l,0,f};
    const Point e{l,h,n}, g{r,h,n}, i{r,h,f}, j{l,h,f};
    const Point orange{0.94f,0.45f,0.15f};
    quad(cube, a,b,g,e, orange);
    quad(cube, b,c,i,g, {0.73f,0.29f,0.08f});
    quad(cube, c,d,j,i, orange);
    quad(cube, d,a,e,j, {0.81f,0.34f,0.11f});
    quad(cube, e,g,i,j, {1.0f,0.66f,0.27f});
    quad(cube, d,c,b,a, orange);

    constexpr int sides = 24;
    constexpr float x = 0.2f, z = 0.65f, radius = 0.65f, top = 1.65f;
    const auto ring = [=](int side, float y) {
        const float angle = (side % sides) * (6.283185307f / sides);
        return Point{x + radius * std::cos(angle), y, z + radius * std::sin(angle)};
    };
    for (int side = 0; side < sides; ++side) {
        const Point p = ring(side, 0), q = ring(side + 1, 0);
        const Point u = ring(side, top), v = ring(side + 1, top);
        quad(cylinder, p,q,v,u, {0.43f,0.53f,0.95f});
        triangle(cylinder, {x,top,z}, v,u, {0.67f,0.74f,1.0f});
        triangle(cylinder, {x,0,z}, p,q, {0.43f,0.53f,0.95f});
    }
    return meshes;
}

}
