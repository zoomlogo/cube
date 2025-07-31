#include <array>
#include <print>
#include <cmath>
#include "mat4.hpp"

// constructors
Mat4::Mat4() {
    for (u8 i = 0; i < 16; i++)
        val[i] = 0;
}

Mat4::Mat4(f32 a) {
    for (u8 i = 0; i < 16; i++)
        val[i] = a;
}

Mat4::Mat4(f32 v[16]) {
    for (u8 i = 0; i < 16; i++)
        val[i] = v[i];
}

Mat4::Mat4(Vec4 c1, Vec4 c2, Vec4 c3, Vec4 c4) {
    val[0] = c1.x; val[1] = c2.x; val[2] = c3.x; val[3] = c4.x;
    val[4] = c1.y; val[5] = c2.y; val[6] = c3.y; val[7] = c4.y;
    val[8] = c1.z; val[9] = c2.z; val[10] = c3.z; val[11] = c4.z;
    val[12] = c1.w; val[13] = c2.w; val[14] = c3.w; val[15] = c4.w;
}

// static constructors
Mat4 Mat4::I() {
    return Mat4((f32[]) {
        1, 0, 0, 0,
        0, 1, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1
    });
}

Mat4 Mat4::translate(Vec3 origin) {
    return Mat4((f32[]) {
        1, 0, 0, -origin.x,
        0, 1, 0, -origin.y,
        0, 0, 1, -origin.z,
        0, 0, 0, 1
    });
}

Mat4 Mat4::rotate(Vec3 axis, f32 theta) {
    f32 cs = std::cosf(theta);
    f32 sn = std::sinf(theta);
    axis = axis.normalized();
    f32 x = axis.x, y = axis.y, z = axis.z;
    return Mat4((f32[]) {
        x*x*(1-cs)+cs, y*x*(1-cs)-z*sn, z*x*(1-cs)+y*sn, 0,
        x*y*(1-cs)+z*sn, y*y*(1-cs)+cs, z*y*(1-cs)-x*sn, 0,
        x*z*(1-cs)-y*sn, y*z*(1-cs)+x*sn, z*z*(1-cs)+cs, 0,
        0, 0, 0, 1
    });
}

Mat4 Mat4::scale(Vec3 scalars) {
    return Mat4((f32[]) {
        scalars.x, 0, 0, 0,
        0, scalars.y, 0, 0,
        0, 0, scalars.z, 0,
        0, 0, 0, 1
    });
}

// static helpers
std::array<Vec4, 4> Mat4::rows(Mat4 mat) {
    return std::array<Vec4, 4>{
        Vec4(mat.val[0], mat.val[1], mat.val[2], mat.val[3]),
        Vec4(mat.val[4], mat.val[5], mat.val[6], mat.val[7]),
        Vec4(mat.val[8], mat.val[9], mat.val[10], mat.val[11]),
        Vec4(mat.val[12], mat.val[13], mat.val[14], mat.val[15]),
    };
}

std::array<Vec4, 4> Mat4::cols(Mat4 mat) {
    return std::array<Vec4, 4>{
        Vec4(mat.val[0], mat.val[4], mat.val[8], mat.val[12]),
        Vec4(mat.val[1], mat.val[5], mat.val[9], mat.val[13]),
        Vec4(mat.val[2], mat.val[6], mat.val[10], mat.val[14]),
        Vec4(mat.val[3], mat.val[7], mat.val[11], mat.val[15]),
    };
}

// basics
void Mat4::print() const {
    for (u8 i = 0; i < 16;) {
        f32 x = val[i++];
        f32 y = val[i++];
        f32 z = val[i++];
        f32 w = val[i++];
        std::println("[{} {} {} {}]", x, y, z, w);
    }
}

bool Mat4::operator==(const Mat4 &other) const {
    bool result = true;
    for (u8 i = 0; i < 16; i++)
        result &= val[i] == other.val[i];
    return result;
}

// arithmetic
Mat4 Mat4::operator+(const Mat4 &other) const {
    Mat4 mat{};
    for (u8 i = 0; i < 16; i++)
        mat.val[i] = val[i] + other.val[i];
    return mat;
}

Mat4 Mat4::operator-(const Mat4 &other) const {
    Mat4 mat{};
    for (u8 i = 0; i < 16; i++)
        mat.val[i] = val[i] + other.val[i];
    return mat;
}

// matmul
Mat4 Mat4::operator*(const Mat4 &other) const {
    Mat4 mat{};
    std::array<Vec4, 4> rw = Mat4::rows(*this);
    std::array<Vec4, 4> cl = Mat4::cols(other);
    for (u8 i = 0; i < 16; i++)
        mat.val[i] = Vec4::dot(rw[i / 4], cl[i % 4]);
    return mat;
}

Vec4 Mat4::operator*(const Vec4 &other) const {
    Vec4 vec{};
    std::array<Vec4, 4> rws = Mat4::rows(*this);
    vec.x = Vec4::dot(other, rws[0]);
    vec.y = Vec4::dot(other, rws[1]);
    vec.z = Vec4::dot(other, rws[2]);
    vec.w = Vec4::dot(other, rws[3]);
    return vec;
}

Vec3 Mat4::operator*(const Vec3 &other) const {
    Vec4 vec{};
    std::array<Vec4, 4> rws = Mat4::rows(*this);
    Vec4 other4{other};
    vec.x = Vec4::dot(other4, rws[0]);
    vec.y = Vec4::dot(other4, rws[1]);
    vec.z = Vec4::dot(other4, rws[2]);
    vec.w = Vec4::dot(other4, rws[3]);
    return (1 / vec.w) * Vec3(vec.x, vec.y, vec.z);
}

// matrix operations
Mat4 Mat4::T() const {
    std::array<Vec4, 4> rws = Mat4::rows(*this);
    return Mat4(rws[0], rws[1], rws[2], rws[3]);
}
