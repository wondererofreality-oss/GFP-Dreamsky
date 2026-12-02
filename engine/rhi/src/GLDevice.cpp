#include "GLDevice.hpp"

#include <cstdlib>

#include "dreamsky/core/Log.hpp"
#include "dreamsky/rhi/gl33/Loader.hpp"

namespace dreamsky {

namespace {

bool parse_version(const char* version_string, int* major, int* minor) {
    if (version_string == nullptr) {
        return false;
    }
    char* end = nullptr;
    const long parsed_major = std::strtol(version_string, &end, 10);
    if (end == version_string || *end != '.') {
        return false;
    }
    const long parsed_minor = std::strtol(end + 1, &end, 10);
    *major = static_cast<int>(parsed_major);
    *minor = static_cast<int>(parsed_minor);
    return true;
}

}  // namespace

std::unique_ptr<RenderDevice> RenderDevice::create_opengl(GLGetProcAddressFn get_proc,
                                                          void* user) {
    return std::make_unique<GLDevice>(get_proc, user);
}

GLDevice::GLDevice(GLGetProcAddressFn get_proc, void* user) : get_proc_(get_proc), user_(user) {}

bool GLDevice::initialize() {
    if (get_proc_ == nullptr) {
        log_warn("OpenGL device: no function loader provided");
        return false;
    }

    if (!gl33::load(get_proc_, user_)) {
        log_warn("OpenGL device: failed to load function ", gl33::missing_function());
        return false;
    }

    int major = 0;
    int minor = 0;
    if (!parse_version(reinterpret_cast<const char*>(gl33::GetString(gl33::GL_VERSION)), &major,
                       &minor)) {
        log_warn("OpenGL device: could not query GL version (no current context?)");
        return false;
    }

    if (major < 3 || (major == 3 && minor < 3)) {
        log_warn("OpenGL device: GL ", major, ".", minor, " found, 3.3+ required");
        return false;
    }

    log_info("OpenGL device initialized: GL ", major, ".", minor);
    return true;
}

void GLDevice::shutdown() {
    log_info("OpenGL device shut down after ", stats_.frame_index, " frame(s)");
}

void GLDevice::set_viewport(u32 width, u32 height) {
    width_ = width;
    height_ = height;
}

void GLDevice::begin_frame(Vec4 clear_color) {
    gl33::Viewport(0, 0, static_cast<gl33::GLsizei>(width_), static_cast<gl33::GLsizei>(height_));
    gl33::ClearColor(clear_color.x, clear_color.y, clear_color.z, clear_color.w);
    gl33::Clear(gl33::GL_COLOR_BUFFER_BIT | gl33::GL_DEPTH_BUFFER_BIT);
    stats_.draw_calls = 0;
}

void GLDevice::end_frame() {
    stats_.frame_index += 1;
}

}  // namespace dreamsky
