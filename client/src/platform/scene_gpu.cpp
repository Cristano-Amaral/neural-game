#include "scene_gpu.hpp"
#include "scene_mesh.hpp"

#include <SDL3/SDL_error.h>

#include "scene_vs.hpp"
#include "scene_ps.hpp"

#include <cstddef>
#include <cstring>
#include <memory>

namespace neural_game::platform {

namespace {
std::string failure(const char* stage)
{
    return std::string(stage) + ": " + SDL_GetError();
}
}

SceneGpu::~SceneGpu()
{
    SDL_ReleaseGPUTexture(device_, depth_);
    SDL_ReleaseGPUBuffer(device_, vertices_);
    SDL_ReleaseGPUGraphicsPipeline(device_, pipeline_);
}

std::string SceneGpu::initialize(SDL_GPUTextureFormat color_format)
{
    const auto release_shader = [this](SDL_GPUShader* shader) {
        SDL_ReleaseGPUShader(device_, shader);
    };
    SDL_GPUShaderCreateInfo shader{};
    shader.format = SDL_GPU_SHADERFORMAT_DXIL;
    shader.stage = SDL_GPU_SHADERSTAGE_VERTEX;
    shader.entrypoint = "vertex_main";
    shader.code = scene_vs;
    shader.code_size = sizeof(scene_vs);
    shader.num_uniform_buffers = 1;
    const std::unique_ptr<SDL_GPUShader, decltype(release_shader)> vs(
        SDL_CreateGPUShader(device_, &shader), release_shader);
    if (!vs) return failure("SDL_CreateGPUShader(vertex)");

    shader.stage = SDL_GPU_SHADERSTAGE_FRAGMENT;
    shader.entrypoint = "fragment_main";
    shader.code = scene_ps;
    shader.code_size = sizeof(scene_ps);
    shader.num_uniform_buffers = 0;
    const std::unique_ptr<SDL_GPUShader, decltype(release_shader)> ps(
        SDL_CreateGPUShader(device_, &shader), release_shader);
    if (!ps) return failure("SDL_CreateGPUShader(fragment)");

    const SDL_GPUVertexBufferDescription binding{0, sizeof(Vertex), SDL_GPU_VERTEXINPUTRATE_VERTEX, 0};
    const SDL_GPUVertexAttribute attributes[] = {
        {0, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, offsetof(Vertex, position)},
        {1, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, offsetof(Vertex, color)}
    };
    SDL_GPUColorTargetDescription color{};
    color.format = color_format;
    SDL_GPUGraphicsPipelineCreateInfo pipeline{};
    pipeline.vertex_shader = vs.get();
    pipeline.fragment_shader = ps.get();
    pipeline.vertex_input_state = {&binding, 1, attributes, 2};
    pipeline.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    pipeline.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
    pipeline.depth_stencil_state.enable_depth_test = true;
    pipeline.depth_stencil_state.enable_depth_write = true;
    pipeline.depth_stencil_state.compare_op = SDL_GPU_COMPAREOP_LESS;
    pipeline.target_info.color_target_descriptions = &color;
    pipeline.target_info.num_color_targets = 1;
    pipeline.target_info.has_depth_stencil_target = true;
    pipeline.target_info.depth_stencil_format = SDL_GPU_TEXTUREFORMAT_D32_FLOAT;
    pipeline_ = SDL_CreateGPUGraphicsPipeline(device_, &pipeline);
    if (!pipeline_) return failure("SDL_CreateGPUGraphicsPipeline");

    const auto meshes = make_scene_meshes();
    Uint32 bytes = 0;
    for (std::size_t index = 0; index < meshes.size(); ++index) {
        counts_[index] = static_cast<Uint32>(meshes[index].size());
        bytes += counts_[index] * sizeof(Vertex);
    }
    SDL_GPUBufferCreateInfo buffer{};
    buffer.usage = SDL_GPU_BUFFERUSAGE_VERTEX;
    buffer.size = bytes;
    vertices_ = SDL_CreateGPUBuffer(device_, &buffer);
    if (!vertices_) return failure("SDL_CreateGPUBuffer");

    const auto release_transfer = [this](SDL_GPUTransferBuffer* transfer) {
        SDL_ReleaseGPUTransferBuffer(device_, transfer);
    };
    SDL_GPUTransferBufferCreateInfo upload{};
    upload.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    upload.size = bytes;
    const std::unique_ptr<SDL_GPUTransferBuffer, decltype(release_transfer)> transfer(
        SDL_CreateGPUTransferBuffer(device_, &upload), release_transfer);
    if (!transfer) return failure("SDL_CreateGPUTransferBuffer");

    auto* mapped = static_cast<unsigned char*>(SDL_MapGPUTransferBuffer(device_, transfer.get(), false));
    if (!mapped) return failure("SDL_MapGPUTransferBuffer");
    for (const auto& mesh : meshes) {
        const auto size = mesh.size() * sizeof(Vertex);
        std::memcpy(mapped, mesh.data(), size);
        mapped += size;
    }
    SDL_UnmapGPUTransferBuffer(device_, transfer.get());

    auto* commands = SDL_AcquireGPUCommandBuffer(device_);
    if (!commands) return failure("SDL_AcquireGPUCommandBuffer(upload)");
    auto* pass = SDL_BeginGPUCopyPass(commands);
    if (!pass) {
        const auto error = failure("SDL_BeginGPUCopyPass");
        SDL_CancelGPUCommandBuffer(commands);
        return error;
    }
    const SDL_GPUTransferBufferLocation source{transfer.get(), 0};
    const SDL_GPUBufferRegion destination{vertices_, 0, bytes};
    SDL_UploadToGPUBuffer(pass, &source, &destination, false);
    SDL_EndGPUCopyPass(pass);
    if (!SDL_SubmitGPUCommandBuffer(commands)) return failure("SDL_SubmitGPUCommandBuffer(upload)");
    return {};
}

bool SceneGpu::resize_depth(Uint32 width, Uint32 height)
{
    if (depth_ && width_ == width && height_ == height) return true;
    SDL_GPUTextureCreateInfo info{};
    info.type = SDL_GPU_TEXTURETYPE_2D;
    info.format = SDL_GPU_TEXTUREFORMAT_D32_FLOAT;
    info.usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;
    info.width = width;
    info.height = height;
    info.layer_count_or_depth = 1;
    info.num_levels = 1;
    auto* replacement = SDL_CreateGPUTexture(device_, &info);
    if (!replacement) return false;
    SDL_ReleaseGPUTexture(device_, depth_);
    depth_ = replacement;
    width_ = width;
    height_ = height;
    return true;
}

void SceneGpu::draw(SDL_GPURenderPass* pass) const
{
    SDL_BindGPUGraphicsPipeline(pass, pipeline_);
    const SDL_GPUBufferBinding binding{vertices_, 0};
    SDL_BindGPUVertexBuffers(pass, 0, &binding, 1);
    Uint32 offset = 0;
    for (const Uint32 count : counts_) {
        SDL_DrawGPUPrimitives(pass, count, 1, offset, 0);
        offset += count;
    }
}

}
