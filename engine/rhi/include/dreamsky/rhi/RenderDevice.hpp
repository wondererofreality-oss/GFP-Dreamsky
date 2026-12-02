#pragma once

#include <memory>

#include "dreamsky/core/Types.hpp"
#include "dreamsky/math/Vec.hpp"

namespace dreamsky {

struct FrameStats {
    u32 frame_index = 0;
    u32 draw_calls = 0;
};

using GLGetProcAddressFn = void* (*)(const char* name, void* user);

class RenderDevice {
public:
    virtual ~RenderDevice() = default;

    virtual bool initialize() = 0;
    virtual void shutdown() = 0;

    virtual void set_viewport(u32 width, u32 height) = 0;

    virtual void begin_frame(Vec4 clear_color) = 0;
    virtual void end_frame() = 0;

    virtual FrameStats last_frame_stats() const = 0;

    static std::unique_ptr<RenderDevice> create_null();
    static std::unique_ptr<RenderDevice> create_opengl(GLGetProcAddressFn get_proc, void* user);
};

}  // namespace dreamsky
