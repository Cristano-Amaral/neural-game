#pragma once

#include <algorithm>
#include <chrono>
#include <optional>

namespace neural_game::core {

class FrameDelta {
public:
    double sample(std::chrono::steady_clock::time_point now) noexcept
    {
        const double seconds = previous_
            ? std::chrono::duration<double>(now - *previous_).count()
            : 0.0;
        previous_ = now;
        return std::clamp(seconds, 0.0, 0.100);
    }

private:
    std::optional<std::chrono::steady_clock::time_point> previous_;
};

}
