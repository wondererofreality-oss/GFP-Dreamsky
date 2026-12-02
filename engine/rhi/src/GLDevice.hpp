#pragma once

#include "dreamsky/rhi/RenderDevice.hpp"

namespace dreamsky {

class GLDevice final : public RenderDevice {
public:
    GLDevice(GLGetProcAddressFn get_proc, void* user);

    bool initialize() override;
    void shutdown() override;

    void set_viewport(u32 width, u32 height) override;

    void begin_frame(Vec4 clear_color) override;
    void end_frame() override;

    FrameStats last_frame_stats() const override { return stats_; }

private:
    GLGetProcAddressFn get_proc_;
    void* user_;
    u32 width_ = 0;
    u32 height_ = 0;
    FrameStats stats_;
};

}  // namespace dreamsky
