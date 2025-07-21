#include <cmath>

#include "types.hpp"
#include "vec.hpp"
#include "camera.hpp"

Camera::Camera(usize screen_width, usize screen_height)
    : position(Vec3(0, 0, 10)), direction(Vec3(0, 0, -1)), screen_direction(Vec3(1, 0, 0)),
    fov(90.f), zNear(6.f), aspect_ratio(screen_width / (f32) screen_height) {
        width = 2 * zNear * std::tanf(fov * M_PI / 360);
        height = aspect_ratio * width;

        // TODO world 2 screen precompute (and vice versa)
}

Vec3 Camera::world2screen(const Vec3 &coords) const {
    return Vec3();
}

Vec3 Camera::screen2world(const Vec3 &coords) const {
    return Vec3();
}
