#include <SDL3/SDL_gpu.h>

#include <iostream>

int main()
{
    // Enumerates compiled-in backends only; does not initialize SDL or a device.
    const int drivers = SDL_GetNumGPUDrivers();
    std::cout << "SDL_GetNumGPUDrivers linked; compiled-in backends: "
              << drivers << '\n';
    return drivers < 0 ? 1 : 0;
}
