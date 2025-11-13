#ifndef CAMERA_H
#define CAMERA_H

#include <cmath>

struct Vec3 {
    float x, y, z;

    Vec3(float x = 0, float y = 0, float z = 0) : x(x), y(y), z(z) {}

    Vec3 operator-(const Vec3& other) const {
        return Vec3(x - other.x, y - other.y, z - other.z);
    }

    Vec3 operator+(const Vec3& other) const {
        return Vec3(x + other.x, y + other.y, z + other.z);
    }

    Vec3 operator*(float s) const {
        return Vec3(x * s, y * s, z * s);
    }

    float dot(const Vec3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }

    Vec3 cross(const Vec3& other) const {
        return Vec3(
            y * other.z - z * other.y,
            z * other.x - x * other.z,
            x * other.y - y * other.x
        );
    }

    Vec3 normalize() const {
        float len = sqrt(x*x + y*y + z*z);
        if (len > 0.0001f) {
            return Vec3(x/len, y/len, z/len);
        }
        return Vec3(0, 0, 0);
    }
};

// Set custom camera using eye position, look-at point, and up vector
// Computes r, u, l vectors and constructs 4x4 ModelView matrix
// printDebug: if true, prints the matrix to console
void setCamera(Vec3 eye, Vec3 look, Vec3 up, bool printDebug = false);

#endif
