#ifndef PAINTER_H
#define PAINTER_H

#include <vector>

// RGB color structure
struct Color {
    float r, g, b;
    Color(float r = 1.0f, float g = 1.0f, float b = 1.0f) : r(r), g(g), b(b) {}
};

// 3D vertex
struct Vertex3D {
    float x, y, z;
    Vertex3D(float x = 0, float y = 0, float z = 0) : x(x), y(y), z(z) {}
};

// Triangle in 3D space with color
struct Triangle3D {
    Vertex3D v0, v1, v2;
    Color color;

    Triangle3D(Vertex3D v0, Vertex3D v1, Vertex3D v2, Color c)
        : v0(v0), v1(v1), v2(v2), color(c) {}

    // Compute average z-depth (for painter's algorithm sorting)
    float avgZ() const {
        return (v0.z + v1.z + v2.z) / 3.0f;
    }
};

// Render triangles using Painter's Algorithm
// Sorts by average z-depth (far to near) and draws back-to-front
void renderPainter(std::vector<Triangle3D>& triangles, bool showDebug = false);

// Demo: 3 non-intersecting triangles (correct ordering)
void painterCorrectDemo();

// Demo: 2 intersecting triangles (failure case - demonstrates overpaint artifact)
void painterFailDemo();

#endif
