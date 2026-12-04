#include "startup.hpp"
#include "sdl_platform.hpp"

#include <iostream>
#include <string_view>

int main(int argc, char* argv[])
{
    const bool smoke = argc == 2 && std::string_view(argv[1]) == "--smoke";
    if (argc != 1 && !smoke) {
        std::cerr << "Uso: game_client [--smoke]\n";
        return 2;
    }
    // Construct and destroy the platform on the main thread.
    const neural_game::platform::SdlPlatform platform(!smoke);
    if (!platform.initialized()) {
        std::cerr << (smoke ? "Neural Game: falha em SDL_Init(0): "
                            : "Neural Game: falha em SDL_Init(SDL_INIT_VIDEO): ")
                  << platform.error_message() << '\n';
        return 1;
    }

    if (smoke) {
        std::cout << neural_game::core::startup_message();
        return 0;
    }
    return platform.present_solid_window();
}
