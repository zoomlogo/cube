#pragma once
#include <array>
#include "types.hpp"
#include "vec4.hpp"

class Mat4 {
public:
    f32 val[16];

    // constructors
    Mat4();
    Mat4(f32 a);
    Mat4(f32 v[16]);
    Mat4(Vec4 c1, Vec4 c2, Vec4 c3, Vec4 c4);

    // static constructors
    static Mat4 I();
    static Mat4 translate(Vec3 origin);
    static Mat4 rotate(Vec3 axis, f32 theta);
    static Mat4 scale(Vec3 scalars);

    // static helpers
    static std::array<Vec4, 4> rows(Mat4 mat);
    static std::array<Vec4, 4> cols(Mat4 mat);

    // basics
    void print() const;
    bool operator==(const Mat4 &other) const;

    // arithmetic
    Mat4 operator+(const Mat4 &other) const;
    Mat4 operator-(const Mat4 &other) const;

    // matmul
    Mat4 operator*(const Mat4 &other) const;
    Vec4 operator*(const Vec4 &other) const;
    Vec3 operator*(const Vec3 &other) const;

    // matrix operations
    Mat4 T() const;
};
