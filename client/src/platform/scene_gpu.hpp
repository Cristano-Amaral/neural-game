#pragma once

#include <SDL3/SDL_gpu.h>

#include <array>
#include <string>

namespace neural_game::platform {

class SceneGpu {
public:
    explicit SceneGpu(SDL_GPUDevice* device) : device_(device) {}
    ~SceneGpu();
    SceneGpu(const SceneGpu&) = delete;
    SceneGpu& operator=(const SceneGpu&) = delete;

    // Empty on success. Copy the SDL error before local resources unwind.
    std::string initialize(SDL_GPUTextureFormat color_format);
    bool resize_depth(Uint32 width, Uint32 height);
    SDL_GPUTexture* depth() const { return depth_; }
    void draw(SDL_GPURenderPass* pass) const;

private:
    SDL_GPUDevice* device_;
    SDL_GPUBuffer* vertices_ = nullptr;
    SDL_GPUGraphicsPipeline* pipeline_ = nullptr;
    SDL_GPUTexture* depth_ = nullptr;
    Uint32 width_ = 0;
    Uint32 height_ = 0;
    std::array<Uint32, 3> counts_{};
};

}
