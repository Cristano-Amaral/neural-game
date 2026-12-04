#pragma once

#include <string_view>

namespace neural_game::platform {

// One owner for the process-wide SDL lifetime. Use only on the main thread.
class SdlPlatform final {
public:
    explicit SdlPlatform(bool enable_video);
    ~SdlPlatform();

    SdlPlatform(const SdlPlatform&) = delete;
    SdlPlatform& operator=(const SdlPlatform&) = delete;
    SdlPlatform(SdlPlatform&&) = delete;
    SdlPlatform& operator=(SdlPlatform&&) = delete;

    bool initialized() const noexcept;
    // View of SDL's error buffer; consume before destroying this owner.
    std::string_view error_message() const noexcept;
    int present_solid_window() const;

private:
    bool initialized_;
};

}
