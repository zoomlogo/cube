#pragma once
#include "types.hpp"

class Vec3 {
public:
    f32 x, y, z;

    // constructors
    Vec3();
    Vec3(f32 x);
    Vec3(f32 x, f32 y);
    Vec3(f32 x, f32 y, f32 z);

    // basics
    void print() const;
    bool operator==(const Vec3 &other) const;

    // arithmetic
    Vec3 operator+(const Vec3 &other) const;
    Vec3 operator-(const Vec3 &other) const;
    Vec3 operator*(const Vec3 &other) const;
    Vec3 operator/(const Vec3 &other) const;

    // length / norm
    f32 length() const;
    Vec3 normalized() const;
};

// vector operations
Vec3 operator*(f32 w, const Vec3 &vec);
f32 dot(const Vec3 &a, const Vec3 &b);
Vec3 cross(const Vec3 &a, const Vec3 &b);
