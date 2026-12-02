#include "dreamsky/rhi/NullDevice.hpp"

#include "dreamsky/core/Log.hpp"

namespace dreamsky {

std::unique_ptr<RenderDevice> RenderDevice::create_null() {
    return std::make_unique<NullDevice>();
}

bool NullDevice::initialize() {
    log_info("Null RHI device initialized");
    return true;
}

void NullDevice::shutdown() {
    log_info("Null RHI device shut down after ", stats_.frame_index, " frame(s)");
}

void NullDevice::set_viewport(u32 width, u32 height) {
    width_ = width;
    height_ = height;
}

void NullDevice::begin_frame(Vec4 clear_color) {
    clear_color_ = clear_color;
    stats_.draw_calls = 0;
}

void NullDevice::end_frame() {
    stats_.frame_index += 1;
}

}  // namespace dreamsky
