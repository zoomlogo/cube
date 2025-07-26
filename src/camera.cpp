#include <print>
#include <iostream>
#include <cmath>

#include "types.hpp"
#include "linalg/linalg.hpp"
#include "camera.hpp"

void Camera::precompute(usize screen_width, usize screen_height) {
        height = 2 * zNear * std::tanf(fov * M_PI / 360);
        width = aspect_ratio * height;

        // screen to world
        s2w_x_direction = screen_x_direction;
        s2w_y_direction = Vec3::cross(screen_x_direction, direction);
        s2w_origin = position + zNear * direction;
        s2w_origin = s2w_origin - width / 2 * s2w_x_direction - height / 2 * s2w_y_direction;
        s2w_x_direction = s2w_x_direction * width / screen_width;
        s2w_y_direction = s2w_y_direction * height / screen_height;

        // world to screen
        w2s_det1 = s2w_x_direction.x * s2w_y_direction.y - s2w_x_direction.y * s2w_y_direction.x;
        w2s_det2 = s2w_x_direction.z * s2w_y_direction.y - s2w_x_direction.y * s2w_y_direction.z;
        w2s_det3 = s2w_x_direction.x * s2w_y_direction.z - s2w_x_direction.z * s2w_y_direction.x;
}

Camera::Camera(usize screen_width, usize screen_height)
    : position(Vec3(0, 0, 10)),
      direction(Vec3(0, 0, -1)),
      screen_x_direction(Vec3(1, 0, 0)),
      fov(90.f),
      zNear(4.f),
      aspect_ratio(screen_width / (f32) screen_height) {
        precompute(screen_width, screen_height);
}

Camera::Camera(Vec3 position, Vec3 direction, Vec3 screen_direction,
        f32 fov, f32 zNear, usize screen_width, usize screen_height)
    : position(position),
      direction(direction.normalized()),
      screen_x_direction(screen_direction.normalized()),
      fov(fov),
      zNear(zNear),
      aspect_ratio(screen_width / (f32) screen_height) {
        precompute(screen_width, screen_height);
}

void Camera::print() const {
    std::cout << "camera: ";
    Vec3(width, height).print();
}

Vec3 Camera::world2screen(const Vec3 &coords) const {
    f32 zP = Vec3::dot(coords - position, direction);
    Vec3 xyz_ = (zNear / zP) * (coords - position) + position - s2w_origin;

    if (std::fabsf(xyz_.x * w2s_det2 + xyz_.y * w2s_det3 - xyz_.z * w2s_det1) < FEPS)
        return 1 / w2s_det1 * Vec3(
            xyz_.x * s2w_y_direction.y - xyz_.y * s2w_y_direction.x,
            xyz_.y * s2w_x_direction.x - xyz_.x * s2w_x_direction.y
        ) - Vec3(.5f, .5f);

    return Vec3(0, 0, -1);
}

Vec3 Camera::screen2world(const Vec3 &coords) const {
    Vec3 xy = Vec3(coords.x + .5f, coords.y + .5f, 1);
    return Vec3(
        Vec3::dot(Vec3(s2w_x_direction.x, s2w_y_direction.x, s2w_origin.x), xy),
        Vec3::dot(Vec3(s2w_x_direction.y, s2w_y_direction.y, s2w_origin.y), xy),
        Vec3::dot(Vec3(s2w_x_direction.z, s2w_y_direction.z, s2w_origin.z), xy)
    );
}
