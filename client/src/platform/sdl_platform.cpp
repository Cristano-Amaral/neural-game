#include "sdl_platform.hpp"

#define SDL_MAIN_HANDLED
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_error.h>

namespace neural_game::platform {

SdlPlatform::SdlPlatform()
{
    SDL_SetMainReady();
    // Initialize SDL bookkeeping only; no video or other optional subsystems.
    initialized_ = SDL_Init(0);
}

SdlPlatform::~SdlPlatform()
{
    // SDL_Quit is safe even after a failed initialization.
    SDL_Quit();
}

bool SdlPlatform::initialized() const noexcept
{
    return initialized_;
}

std::string_view SdlPlatform::error_message() const noexcept
{
    return SDL_GetError();
}

}
