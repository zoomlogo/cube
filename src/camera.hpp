#pragma once
#include "types.hpp"
#include "vec.hpp"

class Camera {
private:
    Vec3 position;
    Vec3 direction;
    Vec3 screen_direction;  // x direction relative to screen

    f32 fov;  // vertical fov
    f32 zNear;  // near clipping plane distance
    f32 aspect_ratio;
    f32 width;  // screen width in world view
    f32 height;  // screen height in world view

    // TODO world 2 screen precompute (and vice versa)
public:
    // constructors
    Camera(usize screen_width, usize screen_height);
    Camera(Vec3 position, Vec3 direction, Vec3 screen_direction,
            f32 fov, f32 zNear, usize screen_width, usize screen_height);

    Vec3 world2screen(const Vec3 &coords) const;
    Vec3 screen2world(const Vec3 &coords) const;
};
