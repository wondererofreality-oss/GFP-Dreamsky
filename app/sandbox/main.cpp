#include <chrono>
#include <cmath>
#include <memory>

#include "dreamsky/core/Assert.hpp"
#include "dreamsky/core/Log.hpp"
#include "dreamsky/math/Mat.hpp"
#include "dreamsky/math/Vec.hpp"
#include "dreamsky/platform/Window.hpp"
#include "dreamsky/rhi/RenderDevice.hpp"

using namespace dreamsky;

namespace {

constexpr f32 kEpsilon = 1e-4f;
constexpr u32 kFrameCount = 60;

bool nearly_equal(f32 a, f32 b) { return std::fabs(a - b) <= kEpsilon; }

void self_check_vec() {
    Vec3 a{1.0f, 2.0f, 3.0f};
    Vec3 b{4.0f, 5.0f, 6.0f};
    Vec3 sum = a + b;
    DREAMSKY_ASSERT(nearly_equal(sum.x, 5.0f) && nearly_equal(sum.y, 7.0f) &&
                    nearly_equal(sum.z, 9.0f));

    Vec3 c = cross(Vec3{1.0f, 0.0f, 0.0f}, Vec3{0.0f, 1.0f, 0.0f});
    DREAMSKY_ASSERT(nearly_equal(c.x, 0.0f) && nearly_equal(c.y, 0.0f) &&
                    nearly_equal(c.z, 1.0f));

    Vec3 n = normalize(Vec3{3.0f, 0.0f, 4.0f});
    DREAMSKY_ASSERT(nearly_equal(length(n), 1.0f));
}

void self_check_mat() {
    Mat4 i = Mat4::identity();
    Vec3 p = transform_point(i, Vec3{1.0f, 2.0f, 3.0f});
    DREAMSKY_ASSERT(nearly_equal(p.x, 1.0f) && nearly_equal(p.y, 2.0f) &&
                    nearly_equal(p.z, 3.0f));

    Mat4 t = mat4_translate(Vec3{1.0f, 2.0f, 3.0f});
    Vec3 moved = transform_point(t, Vec3{0.0f, 0.0f, 0.0f});
    DREAMSKY_ASSERT(nearly_equal(moved.x, 1.0f) && nearly_equal(moved.y, 2.0f) &&
                    nearly_equal(moved.z, 3.0f));

    Mat4 rot = mat4_rotate(3.14159265f / 2.0f, Vec3{0.0f, 0.0f, 1.0f});
    Vec3 rotated = transform_direction(rot, Vec3{1.0f, 0.0f, 0.0f});
    DREAMSKY_ASSERT(nearly_equal(rotated.x, 0.0f) && nearly_equal(rotated.y, 1.0f));

    Mat4 view = mat4_look_at(Vec3{0.0f, 0.0f, 5.0f}, Vec3{0.0f, 0.0f, 0.0f},
                             Vec3{0.0f, 1.0f, 0.0f});
    Vec3 view_space = transform_point(view, Vec3{0.0f, 0.0f, 0.0f});
    DREAMSKY_ASSERT(nearly_equal(view_space.z, -5.0f));

    Mat4 proj = mat4_perspective(1.0472f, 16.0f / 9.0f, 0.1f, 100.0f);
    Vec3 ndc = transform_point(proj, Vec3{0.0f, 0.0f, -5.0f});
    DREAMSKY_ASSERT(nearly_equal(ndc.x, 0.0f) && nearly_equal(ndc.y, 0.0f));
    DREAMSKY_ASSERT(ndc.z > -1.0f && ndc.z < 1.0f);

    Mat4 ortho = mat4_orthographic(-8.0f, 8.0f, -4.5f, 4.5f, 0.1f, 100.0f);
    Vec3 o = transform_point(ortho, Vec3{8.0f, 4.5f, -50.05f});
    DREAMSKY_ASSERT(nearly_equal(o.x, 1.0f) && nearly_equal(o.y, 1.0f));

    Mat4 inv_t = mat4_inverse(t);
    Vec3 back = transform_point(inv_t, moved);
    DREAMSKY_ASSERT(nearly_equal(back.x, 0.0f) && nearly_equal(back.y, 0.0f) &&
                    nearly_equal(back.z, 0.0f));

    Mat4 tr = t * rot;
    Vec3 composed = transform_point(tr, Vec3{0.0f, 0.0f, 0.0f});
    DREAMSKY_ASSERT(nearly_equal(composed.x, 1.0f) && nearly_equal(composed.y, 2.0f) &&
                    nearly_equal(composed.z, 3.0f));
}

std::unique_ptr<RenderDevice> create_device(const Window& window) {
    (void)window;

    auto gl_device = RenderDevice::create_opengl(nullptr, nullptr);
    if (gl_device->initialize()) {
        return gl_device;
    }
    log_info("OpenGL backend unavailable, falling back to null backend");

    auto null_device = RenderDevice::create_null();
    DREAMSKY_ASSERT(null_device->initialize());
    return null_device;
}

void run_frames(Window& window, RenderDevice& device) {
    const auto start = std::chrono::steady_clock::now();

    device.set_viewport(window.width(), window.height());

    for (u32 i = 0; i < kFrameCount; ++i) {
        window.poll_events();
        if (window.should_close()) {
            break;
        }

        f32 t = static_cast<f32>(i) / static_cast<f32>(kFrameCount);
        device.begin_frame(Vec4{0.2f * t, 0.3f, 0.5f, 1.0f});
        device.end_frame();
        window.swap_buffers();
    }

    const auto elapsed = std::chrono::steady_clock::now() - start;
    const f64 seconds =
        std::chrono::duration<f64>(elapsed).count();
    const FrameStats stats = device.last_frame_stats();
    log_info("Ran ", stats.frame_index, " frame(s) in ", seconds, "s (draw calls: ",
             stats.draw_calls, ")");
}

}  // namespace

int main() {
    log_info("GFP-Dreamsky ", "v0.1.0", " — booting sandbox");

    self_check_vec();
    self_check_mat();
    log_info("Math self-checks passed");

    WindowDesc desc;
    desc.title = "GFP-Dreamsky Sandbox";
    auto window = Window::create(desc);

    auto device = create_device(*window);
    run_frames(*window, *device);

    device->shutdown();
    log_info("Sandbox finished cleanly");
    return 0;
}
