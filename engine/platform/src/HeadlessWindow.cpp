#include "dreamsky/platform/HeadlessWindow.hpp"

#include "dreamsky/core/Log.hpp"

namespace dreamsky {

std::unique_ptr<Window> Window::create(const WindowDesc& desc) {
    return std::make_unique<HeadlessWindow>(desc);
}

HeadlessWindow::HeadlessWindow(const WindowDesc& desc) : width_(desc.width), height_(desc.height) {
    log_info("Headless window created: ", desc.title, " ", desc.width, "x", desc.height);
}

void HeadlessWindow::poll_events() {}

bool HeadlessWindow::should_close() const { return false; }

void HeadlessWindow::swap_buffers() {}

}  // namespace dreamsky
