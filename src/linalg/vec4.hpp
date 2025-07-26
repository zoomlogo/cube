#pragma once
#include "types.hpp"
#include "vec3.hpp"

class Vec4 {
public:
    f32 x, y, z, w;

    // constructors
    Vec4();
    Vec4(f32 x);
    Vec4(f32 x, f32 y);
    Vec4(f32 x, f32 y, f32 z);
    Vec4(f32 x, f32 y, f32 z, f32 w);
    Vec4(Vec3 vec);

    // basics
    void print() const;
    bool operator==(const Vec4 &other) const;

    // arithmetic
    Vec4 operator+(const Vec4 &other) const;
    Vec4 operator-(const Vec4 &other) const;
    Vec4 operator*(const Vec4 &other) const;
    Vec4 operator/(const Vec4 &other) const;

    // length / norm
    f32 length() const;
    Vec4 normalized() const;

    // static methods
    static f32 dot(const Vec4 &a, const Vec4 &b);
};

// scalar-vector multiplication
Vec4 operator*(f32 t, const Vec4 &vec);
