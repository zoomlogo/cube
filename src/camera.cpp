#include <cmath>
#include <iostream>

#include "types.hpp"
#include "vec.hpp"
#include "camera.hpp"

void Camera::precompute(usize screen_width, usize screen_height) {
        height = 2 * zNear * std::tanf(fov * M_PI / 360);
        width = aspect_ratio * height;

        // TODO world 2 screen precompute
        // screen to world
        s2w_x_direction = screen_x_direction;
        s2w_y_direction = cross(screen_x_direction, direction);
        s2w_origin = position + zNear * direction;
        s2w_origin = s2w_origin - width / 2 * s2w_x_direction - height / 2 * s2w_y_direction;
        s2w_x_direction = s2w_x_direction * width / screen_width;
        s2w_y_direction = s2w_y_direction * height / screen_height;
}

Camera::Camera(usize screen_width, usize screen_height)
    : position(Vec3(0, 0, 10)), direction(Vec3(0, 0, -1)), screen_x_direction(Vec3(1, 0, 0)),
    fov(90.f), zNear(6.f), aspect_ratio(screen_width / (f32) screen_height) {
        precompute(screen_width, screen_height);
}

Camera::Camera(Vec3 position, Vec3 direction, Vec3 screen_direction,
        f32 fov, f32 zNear, usize screen_width, usize screen_height)
    : position(position), direction(direction.normalized()), screen_x_direction(screen_direction.normalized()),
    fov(fov), zNear(zNear), aspect_ratio(screen_width / (f32) screen_height) {
        precompute(screen_width, screen_height);
}

void Camera::print() const {
    (new Vec3(width, height))->print();
}

Vec3 Camera::world2screen(const Vec3 &coords) const {
    return Vec3();
}

Vec3 Camera::screen2world(const Vec3 &coords) const {
    Vec3 xy = coords + Vec3(.5f, .5f);
    return Vec3(
        s2w_origin.x + dot(Vec3(s2w_x_direction.x, s2w_y_direction.x), xy),
        s2w_origin.y + dot(Vec3(s2w_x_direction.y, s2w_y_direction.y), xy),
        s2w_origin.z + dot(Vec3(s2w_x_direction.z, s2w_y_direction.z), xy)
    );
}
