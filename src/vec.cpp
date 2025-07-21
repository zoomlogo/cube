#include <iostream>
#include <cmath>

#include "types.hpp"
#include "vec.hpp"

// constructors
Vec3::Vec3() : x(0.f), y(0.f), z(0.f) {}
Vec3::Vec3(f32 x) : x(x), y(x), z(x) {}
Vec3::Vec3(f32 x, f32 y) : x(x), y(y), z(0.f) {}
Vec3::Vec3(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {}

// basics
void Vec3::print() const {
    std::cout << "Vec3(" << x << ", " << y << ", " << z << ")\n";
}
// arithmetic
Vec3 Vec3::operator+(const Vec3 &other) const {
    return Vec3(x + other.x, y + other.y, z + other.z);
}

Vec3 Vec3::operator-(const Vec3 &other) const {
    return Vec3(x - other.x, y - other.y, z - other.z);
}

Vec3 Vec3::operator*(const Vec3 &other) const {
    return Vec3(x * other.x, y * other.y, z * other.z);
}

Vec3 Vec3::operator/(const Vec3 &other) const {
    return Vec3(x / other.x, y / other.y, z / other.z);
}


// length / norm
f32 Vec3::length() const {
    return std::sqrtf(dot(*this, *this));
}

Vec3 Vec3::normalized() const {
    const f32 l = length();
    return Vec3(x / l, y / l, z / l);
}

// vector operations
Vec3 operator*(f32 w, const Vec3 &vec) {
    return Vec3(w * vec.x, w * vec.y, w * vec.z);
}

f32 dot(const Vec3 &a, const Vec3 &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 cross(const Vec3 &a, const Vec3 &b) {
    return Vec3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}
