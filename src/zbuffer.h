#ifndef ZBUFFER_H
#define ZBUFFER_H

#include <cstdint>

// Z-buffer dimensions
const int ZBUFFER_WIDTH = 256;
const int ZBUFFER_HEIGHT = 256;

// RGB color structure
struct RGB {
    uint8_t r, g, b;
    RGB(uint8_t r = 0, uint8_t g = 0, uint8_t b = 0) : r(r), g(g), b(b) {}
};

// 2D point for screen coordinates
struct Point2D {
    int x, y;
    float z;  // depth value
    Point2D(int x = 0, int y = 0, float z = 0) : x(x), y(y), z(z) {}
};

// Initialize/clear the z-buffer and frame buffer
void zbufferClear();

// Draw a triangle with z-buffer testing
// x0,y0,z0 - first vertex (screen coords + depth)
// x1,y1,z1 - second vertex
// x2,y2,z2 - third vertex
// color - RGB color for the triangle
void zbufferDrawTriangle(int x0, int y0, float z0, RGB color0,
                        int x1, int y1, float z1, RGB color1,
                        int x2, int y2, float z2, RGB color2);

// Write color buffer to PPM file (can be viewed as PNG-like)
void zbufferWritePPMColor(const char* filename);

// Write depth buffer to PGM file (grayscale)
void zbufferWritePGMDepth(const char* filename);

// Demo function showing z-buffer with overlapping triangles
void zbufferDemo();

#endif
