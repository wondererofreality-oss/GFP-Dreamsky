#pragma once

#include <memory>

#include "dreamsky/core/Types.hpp"
#include "dreamsky/math/Vec.hpp"

namespace dreamsky {

struct FrameStats {
    u32 frame_index = 0;
    u32 draw_calls = 0;
};

class RenderDevice {
public:
    virtual ~RenderDevice() = default;

    virtual bool initialize() = 0;
    virtual void shutdown() = 0;

    virtual void begin_frame(Vec4 clear_color) = 0;
    virtual void end_frame() = 0;

    virtual FrameStats last_frame_stats() const = 0;

    static std::unique_ptr<RenderDevice> create_null();
};

}  // namespace dreamsky
