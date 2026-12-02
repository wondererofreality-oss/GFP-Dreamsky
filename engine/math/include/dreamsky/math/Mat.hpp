#pragma once

#include "dreamsky/core/Types.hpp"
#include "dreamsky/math/Vec.hpp"

namespace dreamsky {

struct Mat4 {
    f32 m[16];

    static Mat4 identity();
};

Mat4 operator*(const Mat4& a, const Mat4& b);

Vec3 transform_point(const Mat4& a, Vec3 p);
Vec3 transform_direction(const Mat4& a, Vec3 v);

Mat4 mat4_translate(Vec3 t);
Mat4 mat4_scale(Vec3 s);
Mat4 mat4_rotate(f32 angle_radians, Vec3 axis);
Mat4 mat4_look_at(Vec3 eye, Vec3 target, Vec3 up);
Mat4 mat4_perspective(f32 fov_y_radians, f32 aspect, f32 z_near, f32 z_far);
Mat4 mat4_orthographic(f32 left, f32 right, f32 bottom, f32 top, f32 z_near, f32 z_far);
Mat4 mat4_inverse(const Mat4& a);

}  // namespace dreamsky
