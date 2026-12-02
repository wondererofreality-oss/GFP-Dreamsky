#pragma once

#include "dreamsky/rhi/RenderDevice.hpp"

namespace dreamsky {

class NullDevice final : public RenderDevice {
public:
    bool initialize() override;
    void shutdown() override;

    void begin_frame(Vec4 clear_color) override;
    void end_frame() override;

    FrameStats last_frame_stats() const override { return stats_; }

private:
    FrameStats stats_;
    Vec4 clear_color_{};
};

}  // namespace dreamsky
