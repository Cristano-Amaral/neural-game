#include "frame_delta.hpp"

#include <iostream>

int main()
{
    using namespace std::chrono_literals;
    neural_game::core::FrameDelta delta;
    const std::chrono::steady_clock::time_point start{};
    const auto check = [&](const char* label, auto elapsed, double expected) {
        const double actual = delta.sample(start + elapsed);
        if (actual == expected) {
            return true;
        }
        std::cerr << label << ": expected " << expected << ", got " << actual << '\n';
        return false;
    };

    return check("first", 20ms, 0.0) &&
           check("equal", 20ms, 0.0) &&
           check("seconds", 36ms, 0.016) &&
           check("exact limit", 136ms, 0.100) &&
           check("long pause", 2136ms, 0.100) &&
           check("recovery", 2152ms, 0.016) &&
           check("reversed", 2140ms, 0.0) &&
           check("recovery after reversed sample", 2156ms, 0.016) ? 0 : 1;
}
