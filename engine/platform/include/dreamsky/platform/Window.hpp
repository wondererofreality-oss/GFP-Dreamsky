#pragma once

#include <memory>
#include <string>

#include "dreamsky/core/Types.hpp"

namespace dreamsky {

struct WindowDesc {
    std::string title = "GFP-Dreamsky";
    u32 width = 1280;
    u32 height = 720;
};

class Window {
public:
    virtual ~Window() = default;

    virtual void poll_events() = 0;
    virtual bool should_close() const = 0;
    virtual void swap_buffers() = 0;
    virtual u32 width() const = 0;
    virtual u32 height() const = 0;

    static std::unique_ptr<Window> create(const WindowDesc& desc);
};

}  // namespace dreamsky
