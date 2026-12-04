#include "sdl_platform.hpp"
#include "frame_delta.hpp"
#include "scene_gpu.hpp"
#include "scene_camera.hpp"
#include <glm/gtc/type_ptr.hpp>

#define SDL_MAIN_HANDLED
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>

#include <iostream>
#include <memory>

namespace neural_game::platform {

namespace {

int report_error(const char* stage)
{
    std::cerr << "Neural Game: falha em " << stage << ": " << SDL_GetError() << '\n';
    return 1;
}

struct WindowClaim {
    SDL_GPUDevice* device;
    SDL_Window* window;

    ~WindowClaim() { SDL_ReleaseWindowFromGPUDevice(device, window); }
};

bool closes_window(const SDL_Event& event, SDL_WindowID window_id)
{
    return event.type == SDL_EVENT_QUIT ||
           (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED &&
            event.window.windowID == window_id);
}

bool process_events(SDL_WindowID window_id)
{
    SDL_Event event;
    if (SDL_WaitEventTimeout(&event, 16)) {
        do {
            if (closes_window(event, window_id)) {
                return false;
            }
        } while (SDL_PollEvent(&event));
    }
    return true;
}

void update_frame(double /*delta_seconds*/)
{
    // Gameplay state will be introduced in later milestones.
}

}

SdlPlatform::SdlPlatform(bool enable_video)
{
    SDL_SetMainReady();
    initialized_ = SDL_Init(enable_video ? SDL_INIT_VIDEO : 0);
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

int SdlPlatform::present_solid_window() const
{
    const std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)> window(
        SDL_CreateWindow("Neural Game - M1.4", 960, 540, SDL_WINDOW_RESIZABLE), SDL_DestroyWindow);
    if (!window) {
        return report_error("SDL_CreateWindow");
    }

    const std::unique_ptr<SDL_GPUDevice, decltype(&SDL_DestroyGPUDevice)> device(
        SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_DXIL,
                            false, nullptr),
        SDL_DestroyGPUDevice);
    if (!device) {
        return report_error("SDL_CreateGPUDevice");
    }
    if (!SDL_ClaimWindowForGPUDevice(device.get(), window.get())) {
        return report_error("SDL_ClaimWindowForGPUDevice");
    }
    const WindowClaim claim{device.get(), window.get()};
    const SDL_WindowID window_id = SDL_GetWindowID(window.get());
    std::cout << "Neural Game: SDL GPU driver: "
              << SDL_GetGPUDeviceDriver(device.get()) << std::endl;

    SceneGpu scene(device.get());
    const auto scene_error = scene.initialize(SDL_GetGPUSwapchainTextureFormat(device.get(), window.get()));
    if (!scene_error.empty()) {
        std::cerr << "Neural Game: falha em " << scene_error << '\n';
        return 1;
    }

    core::FrameDelta delta;
    const SceneCamera camera;
    glm::mat4 view_projection{1.0f};
    Uint32 projection_width = 0, projection_height = 0;
    static_assert(sizeof(glm::mat4) == 64);
    while (process_events(window_id)) {
        update_frame(delta.sample(std::chrono::steady_clock::now()));

        int pixel_width = 0, pixel_height = 0;
        if (!SDL_GetWindowSizeInPixels(window.get(), &pixel_width, &pixel_height)) {
            return report_error("SDL_GetWindowSizeInPixels");
        }
        if (pixel_width <= 0 || pixel_height <= 0) {
            SDL_Delay(8);
            continue;
        }
        SDL_GPUCommandBuffer* commands = SDL_AcquireGPUCommandBuffer(device.get());
        if (!commands) {
            return report_error("SDL_AcquireGPUCommandBuffer");
        }
        SDL_GPUTexture* texture = nullptr;
        Uint32 width = 0, height = 0;
        if (!SDL_AcquireGPUSwapchainTexture(commands, window.get(), &texture, &width, &height)) {
            const int result = report_error("SDL_AcquireGPUSwapchainTexture");
            SDL_CancelGPUCommandBuffer(commands);
            return result;
        }
        if (!texture) {
            if (!SDL_CancelGPUCommandBuffer(commands)) {
                return report_error("SDL_CancelGPUCommandBuffer");
            }
            SDL_Delay(8);
            continue;
        }

        if (width == 0 || height == 0) {
            // Acquired swapchain textures must be submitted even without a render pass.
            if (!SDL_SubmitGPUCommandBuffer(commands)) {
                return report_error("SDL_SubmitGPUCommandBuffer(empty drawable)");
            }
            SDL_Delay(8);
            continue;
        }
        if (width != projection_width || height != projection_height) {
            view_projection = *camera.view_projection(width, height);
            projection_width = width;
            projection_height = height;
            std::cout << "Neural Game: drawable " << width << 'x' << height << std::endl;
        }
        SDL_PushGPUVertexUniformData(commands, 0, glm::value_ptr(view_projection),
                                     sizeof(view_projection));
        SDL_GPUColorTargetInfo target{};
        target.texture = texture;
        target.clear_color = {0.04f, 0.25f, 0.38f, 1.0f};
        target.load_op = SDL_GPU_LOADOP_CLEAR;
        target.store_op = SDL_GPU_STOREOP_STORE;
        if (!scene.resize_depth(width, height)) {
            const int result = report_error("SDL_CreateGPUTexture(depth)");
            SDL_SubmitGPUCommandBuffer(commands);
            return result;
        }
        SDL_GPUDepthStencilTargetInfo depth{};
        depth.texture = scene.depth();
        depth.clear_depth = 1.0f;
        depth.load_op = SDL_GPU_LOADOP_CLEAR;
        depth.store_op = SDL_GPU_STOREOP_DONT_CARE;
        depth.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE;
        depth.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;
        SDL_GPURenderPass* pass = SDL_BeginGPURenderPass(commands, &target, 1, &depth);
        if (!pass) {
            const int result = report_error("SDL_BeginGPURenderPass");
            // Once a swapchain texture is acquired, the buffer cannot be canceled.
            SDL_SubmitGPUCommandBuffer(commands);
            return result;
        }
        scene.draw(pass);
        SDL_EndGPURenderPass(pass);
        if (!SDL_SubmitGPUCommandBuffer(commands)) {
            return report_error("SDL_SubmitGPUCommandBuffer");
        }
    }
    return 0;
}

}
