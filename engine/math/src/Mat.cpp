#include "dreamsky/math/Mat.hpp"

#include <cmath>

namespace dreamsky {

namespace {

inline f32 mc(const Mat4& a, int col, int row) { return a.m[col * 4 + row]; }

inline Mat4 make_mat4(f32 m00, f32 m01, f32 m02, f32 m03, f32 m10, f32 m11, f32 m12, f32 m13,
                      f32 m20, f32 m21, f32 m22, f32 m23, f32 m30, f32 m31, f32 m32, f32 m33) {
    Mat4 out{};
    out.m[0] = m00; out.m[1] = m01; out.m[2] = m02; out.m[3] = m03;
    out.m[4] = m10; out.m[5] = m11; out.m[6] = m12; out.m[7] = m13;
    out.m[8] = m20; out.m[9] = m21; out.m[10] = m22; out.m[11] = m23;
    out.m[12] = m30; out.m[13] = m31; out.m[14] = m32; out.m[15] = m33;
    return out;
}

}  // namespace

Mat4 Mat4::identity() {
    return make_mat4(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
                     0.0f, 0.0f, 0.0f, 1.0f);
}

Mat4 operator*(const Mat4& a, const Mat4& b) {
    Mat4 out{};
    for (int col = 0; col < 4; ++col) {
        for (int row = 0; row < 4; ++row) {
            f32 sum = 0.0f;
            for (int k = 0; k < 4; ++k) {
                sum += mc(a, k, row) * mc(b, col, k);
            }
            out.m[col * 4 + row] = sum;
        }
    }
    return out;
}

Vec3 transform_point(const Mat4& a, Vec3 p) {
    f32 x = mc(a, 0, 0) * p.x + mc(a, 1, 0) * p.y + mc(a, 2, 0) * p.z + mc(a, 3, 0);
    f32 y = mc(a, 0, 1) * p.x + mc(a, 1, 1) * p.y + mc(a, 2, 1) * p.z + mc(a, 3, 1);
    f32 z = mc(a, 0, 2) * p.x + mc(a, 1, 2) * p.y + mc(a, 2, 2) * p.z + mc(a, 3, 2);
    f32 w = mc(a, 0, 3) * p.x + mc(a, 1, 3) * p.y + mc(a, 2, 3) * p.z + mc(a, 3, 3);
    if (w != 0.0f) {
        x /= w;
        y /= w;
        z /= w;
    }
    return {x, y, z};
}

Vec3 transform_direction(const Mat4& a, Vec3 v) {
    f32 x = mc(a, 0, 0) * v.x + mc(a, 1, 0) * v.y + mc(a, 2, 0) * v.z;
    f32 y = mc(a, 0, 1) * v.x + mc(a, 1, 1) * v.y + mc(a, 2, 1) * v.z;
    f32 z = mc(a, 0, 2) * v.x + mc(a, 1, 2) * v.y + mc(a, 2, 2) * v.z;
    return {x, y, z};
}

Mat4 mat4_translate(Vec3 t) {
    Mat4 out = Mat4::identity();
    out.m[12] = t.x;
    out.m[13] = t.y;
    out.m[14] = t.z;
    return out;
}

Mat4 mat4_scale(Vec3 s) {
    Mat4 out{};
    out.m[0] = s.x;
    out.m[5] = s.y;
    out.m[10] = s.z;
    out.m[15] = 1.0f;
    return out;
}

Mat4 mat4_rotate(f32 angle_radians, Vec3 axis) {
    Vec3 a = normalize(axis);
    f32 c = std::cos(angle_radians);
    f32 s = std::sin(angle_radians);
    f32 t = 1.0f - c;
    f32 x = a.x;
    f32 y = a.y;
    f32 z = a.z;

    return make_mat4(t * x * x + c, t * x * y + s * z, t * x * z - s * y, 0.0f,
                     t * x * y - s * z, t * y * y + c, t * y * z + s * x, 0.0f,
                     t * x * z + s * y, t * y * z - s * x, t * z * z + c, 0.0f,
                     0.0f, 0.0f, 0.0f, 1.0f);
}

Mat4 mat4_look_at(Vec3 eye, Vec3 target, Vec3 up) {
    Vec3 forward = normalize(target - eye);
    Vec3 right = normalize(cross(forward, up));
    Vec3 cam_up = cross(right, forward);

    return make_mat4(right.x, cam_up.x, -forward.x, 0.0f,
                     right.y, cam_up.y, -forward.y, 0.0f,
                     right.z, cam_up.z, -forward.z, 0.0f,
                     -dot(right, eye), -dot(cam_up, eye), dot(forward, eye), 1.0f);
}

Mat4 mat4_perspective(f32 fov_y_radians, f32 aspect, f32 z_near, f32 z_far) {
    f32 f = 1.0f / std::tan(fov_y_radians * 0.5f);
    f32 fn = 1.0f / (z_near - z_far);

    Mat4 out{};
    out.m[0] = f / aspect;
    out.m[5] = f;
    out.m[10] = (z_far + z_near) * fn;
    out.m[11] = -1.0f;
    out.m[14] = 2.0f * z_far * z_near * fn;
    return out;
}

Mat4 mat4_orthographic(f32 left, f32 right, f32 bottom, f32 top, f32 z_near, f32 z_far) {
    f32 rl = 1.0f / (right - left);
    f32 tb = 1.0f / (top - bottom);
    f32 fn = 1.0f / (z_far - z_near);

    return make_mat4(2.0f * rl, 0.0f, 0.0f, 0.0f,
                     0.0f, 2.0f * tb, 0.0f, 0.0f,
                     0.0f, 0.0f, 2.0f * fn, 0.0f,
                     -(right + left) * rl, -(top + bottom) * tb, -(z_far + z_near) * fn, 1.0f);
}

Mat4 mat4_inverse(const Mat4& a) {
    f32 m[16];
    for (int i = 0; i < 16; ++i) m[i] = a.m[i];

    f32 inv[16];
    inv[0] = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] +
             m[9] * m[7] * m[14] + m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
    inv[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] -
             m[8] * m[7] * m[14] - m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
    inv[8] = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] +
             m[8] * m[7] * m[13] + m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
    inv[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] -
              m[8] * m[6] * m[13] - m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
    inv[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] -
             m[9] * m[3] * m[14] - m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
    inv[5] = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] +
             m[8] * m[3] * m[14] + m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
    inv[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] -
             m[8] * m[3] * m[13] - m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
    inv[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] +
              m[8] * m[2] * m[13] + m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
    inv[2] = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] +
             m[5] * m[3] * m[14] + m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
    inv[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] -
             m[4] * m[3] * m[14] - m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
    inv[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] +
              m[4] * m[3] * m[13] + m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
    inv[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] -
              m[4] * m[2] * m[13] - m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
    inv[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] -
             m[5] * m[3] * m[10] - m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
    inv[7] = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] +
             m[4] * m[3] * m[10] + m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
    inv[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] -
              m[4] * m[3] * m[9] - m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
    inv[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] +
              m[4] * m[2] * m[9] + m[8] * m[1] * m[6] - m[8] * m[2] * m[5];

    f32 det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
    if (det == 0.0f) {
        return Mat4::identity();
    }
    f32 inv_det = 1.0f / det;

    Mat4 out{};
    for (int i = 0; i < 16; ++i) out.m[i] = inv[i] * inv_det;
    return out;
}

}  // namespace dreamsky
