#include "dreamsky/math/Vec.hpp"

#include <cmath>

namespace dreamsky {

f32 length(Vec2 v) { return std::sqrt(dot(v, v)); }

f32 length(Vec3 v) { return std::sqrt(dot(v, v)); }

Vec2 normalize(Vec2 v) {
    f32 len = length(v);
    return (len > 0.0f) ? Vec2{v.x / len, v.y / len} : Vec2{0.0f, 0.0f};
}

Vec3 normalize(Vec3 v) {
    f32 len = length(v);
    return (len > 0.0f) ? Vec3{v.x / len, v.y / len, v.z / len} : Vec3{0.0f, 0.0f, 0.0f};
}

}  // namespace dreamsky
