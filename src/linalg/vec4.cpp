#include <print>
#include <cmath>

#include "types.hpp"
#include "vec4.hpp"

// constructors
Vec4::Vec4() : x(0.f), y(0.f), z(0.f), w(0.f) {}
Vec4::Vec4(f32 x) : x(x), y(x), z(x), w(x) {}
Vec4::Vec4(f32 x, f32 y) : x(x), y(y), z(0.f), w(0.f) {}
Vec4::Vec4(f32 x, f32 y, f32 z) : x(x), y(y), z(z), w(0.f) {}
Vec4::Vec4(f32 x, f32 y, f32 z, f32 w) : x(x), y(y), z(z), w(w) {}
Vec4::Vec4(Vec3 vec) : x(vec.x), y(vec.y), z(vec.z), w(1.f)  {}

// basics
void Vec4::print() const {
    std::println("Vec4({}, {}, {}, {})", x, y, z, w);
}
// arithmetic
Vec4 Vec4::operator+(const Vec4 &other) const {
    return Vec4(x + other.x, y + other.y, z + other.z, w + other.w);
}

Vec4 Vec4::operator-(const Vec4 &other) const {
    return Vec4(x - other.x, y - other.y, z - other.z, w + other.w);
}

Vec4 Vec4::operator*(const Vec4 &other) const {
    return Vec4(x * other.x, y * other.y, z * other.z, w * other.w);
}

Vec4 Vec4::operator/(const Vec4 &other) const {
    return Vec4(x / other.x, y / other.y, z / other.z, w / other.w);
}


// length / norm
f32 Vec4::length() const {
    return std::sqrtf(Vec4::dot(*this, *this));
}

Vec4 Vec4::normalized() const {
    const f32 l = length();
    return Vec4(x / l, y / l, z / l, w / l);
}

// vector operations
Vec4 operator*(f32 t, const Vec4 &vec) {
    return Vec4(t * vec.x, t * vec.y, t * vec.z, t * vec.w);
}

f32 Vec4::dot(const Vec4 &a, const Vec4 &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}
