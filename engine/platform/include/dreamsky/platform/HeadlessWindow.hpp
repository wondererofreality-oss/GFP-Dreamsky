#pragma once

#include "dreamsky/platform/Window.hpp"

namespace dreamsky {

class HeadlessWindow final : public Window {
public:
    explicit HeadlessWindow(const WindowDesc& desc);

    void poll_events() override;
    bool should_close() const override;
    void swap_buffers() override;
    u32 width() const override { return width_; }
    u32 height() const override { return height_; }

private:
    u32 width_;
    u32 height_;
};

}  // namespace dreamsky
