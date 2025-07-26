#pragma once
#include "types.hpp"
#include "linalg/linalg.hpp"

class Camera {
private:
    Vec3 position;
    Vec3 direction;
    Vec3 screen_x_direction;  // x direction relative to screen

    f32 fov;  // vertical fov
    f32 zNear;  // near clipping plane distance
    f32 aspect_ratio;
    f32 width;  // screen width in world view
    f32 height;  // screen height in world view

    // screen to world
    Vec3 s2w_x_direction;
    Vec3 s2w_y_direction;
    Vec3 s2w_origin;

    // world to screen
    f32 w2s_det1;
    f32 w2s_det2;
    f32 w2s_det3;

    void precompute(usize screen_width, usize screen_height);
public:
    // constructors
    Camera(usize screen_width, usize screen_height);
    Camera(Vec3 position, Vec3 direction, Vec3 screen_direction,
            f32 fov, f32 zNear, usize screen_width, usize screen_height);

    void print() const;

    // coords conversion
    Vec3 world2screen(const Vec3 &coords) const;
    Vec3 screen2world(const Vec3 &coords) const;
};
