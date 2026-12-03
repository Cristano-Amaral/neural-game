#include "startup.hpp"
#include "sdl_platform.hpp"

#include <iostream>

int main()
{
    // Construct and destroy the platform on the main thread.
    const neural_game::platform::SdlPlatform platform;
    if (!platform.initialized()) {
        std::cerr << "Neural Game: falha em SDL_Init(0): "
                  << platform.error_message() << '\n';
        return 1;
    }

    std::cout << neural_game::core::startup_message();
    return 0;
}
