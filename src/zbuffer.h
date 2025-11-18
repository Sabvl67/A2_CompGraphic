#ifndef ZBUFFER_H
#define ZBUFFER_H

#include <cstdint>

const int ZBUFFER_WIDTH = 256;
const int ZBUFFER_HEIGHT = 256;

struct RGB {
    uint8_t r, g, b;
    RGB(uint8_t r = 0, uint8_t g = 0, uint8_t b = 0) : r(r), g(g), b(b) {}
};

struct Point2D {
    int x, y;
    float z;
    Point2D(int x = 0, int y = 0, float z = 0) : x(x), y(y), z(z) {}
};

// Initialize/clear the z-buffer and frame buffer
void zbufferClear();

// x0,y0,z0 - first vertex (screen coords + depth)
// x1,y1,z1 - second vertex
// x2,y2,z2 - third vertex
// color - RGB color for the triangle
void zbufferDrawTriangle(int x0, int y0, float z0, RGB color0,
                        int x1, int y1, float z1, RGB color1,
                        int x2, int y2, float z2, RGB color2);

void zbufferWritePPMColor(const char* filename);

void zbufferWritePGMDepth(const char* filename);

void zbufferDemo();

#endif
