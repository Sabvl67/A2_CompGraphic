#include "zbuffer.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <cstring>

// Static buffers (256x256)
static uint8_t Z[ZBUFFER_HEIGHT][ZBUFFER_WIDTH];       // Depth buffer (0=near, 255=far)
static RGB Frame[ZBUFFER_HEIGHT][ZBUFFER_WIDTH];       // Color buffer

void zbufferClear() {
    // Initialize depth buffer to 255 (farthest depth)
    for (int y = 0; y < ZBUFFER_HEIGHT; y++) {
        for (int x = 0; x < ZBUFFER_WIDTH; x++) {
            Z[y][x] = 255;
            Frame[y][x] = RGB(0, 0, 0);  // Black background
        }
    }
    std::cout << "Z-buffer cleared (256x256, depth initialized to 255)\n";
}

// Helper: Compute barycentric coordinates
// Returns true if point (px, py) is inside triangle, and sets weights
bool barycentric(int px, int py, int x0, int y0, int x1, int y1, int x2, int y2,
                float& w0, float& w1, float& w2) {
    // Compute edge functions
    float denom = (float)((y1 - y2) * (x0 - x2) + (x2 - x1) * (y0 - y2));
    if (fabs(denom) < 0.001f) return false;  // Degenerate triangle

    w0 = (float)((y1 - y2) * (px - x2) + (x2 - x1) * (py - y2)) / denom;
    w1 = (float)((y2 - y0) * (px - x2) + (x0 - x2) * (py - y2)) / denom;
    w2 = 1.0f - w0 - w1;

    // Inside triangle if all weights >= 0
    return (w0 >= 0 && w1 >= 0 && w2 >= 0);
}

// Helper: Clamp value to range [min, max]
inline int clamp(int val, int min, int max) {
    if (val < min) return min;
    if (val > max) return max;
    return val;
}

void zbufferDrawTriangle(int x0, int y0, float z0, RGB color0,
                        int x1, int y1, float z1, RGB color1,
                        int x2, int y2, float z2, RGB color2) {
    // Compute bounding box
    int minX = clamp(std::min({x0, x1, x2}), 0, ZBUFFER_WIDTH - 1);
    int maxX = clamp(std::max({x0, x1, x2}), 0, ZBUFFER_WIDTH - 1);
    int minY = clamp(std::min({y0, y1, y2}), 0, ZBUFFER_HEIGHT - 1);
    int maxY = clamp(std::max({y0, y1, y2}), 0, ZBUFFER_HEIGHT - 1);

    // Rasterize: for each pixel in bounding box
    for (int py = minY; py <= maxY; py++) {
        for (int px = minX; px <= maxX; px++) {
            float w0, w1, w2;

            // Check if pixel is inside triangle using barycentric coords
            if (barycentric(px, py, x0, y0, x1, y1, x2, y2, w0, w1, w2)) {
                // Interpolate depth using barycentric weights
                float z_interp = w0 * z0 + w1 * z1 + w2 * z2;

                // Convert interpolated z to 0-255 range
                // Assuming z is in range [0, 1] where 0=near, 1=far
                // We store as uint8: 0=near, 255=far
                uint8_t z_quantized = (uint8_t)(z_interp * 255.0f);

                // Z-buffer test: update if closer
                if (z_quantized < Z[py][px]) {
                    Z[py][px] = z_quantized;

                    // Interpolate color using barycentric weights
                    uint8_t r = (uint8_t)(w0 * color0.r + w1 * color1.r + w2 * color2.r);
                    uint8_t g = (uint8_t)(w0 * color0.g + w1 * color1.g + w2 * color2.g);
                    uint8_t b = (uint8_t)(w0 * color0.b + w1 * color1.b + w2 * color2.b);

                    Frame[py][px] = RGB(r, g, b);
                }
            }
        }
    }
}

void zbufferWritePPMColor(const char* filename) {
    std::ofstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Error: Cannot write to " << filename << std::endl;
        return;
    }

    // PPM header (P6 = binary RGB)
    file << "P6\n" << ZBUFFER_WIDTH << " " << ZBUFFER_HEIGHT << "\n255\n";

    // Write pixel data (top-to-bottom)
    for (int y = 0; y < ZBUFFER_HEIGHT; y++) {
        for (int x = 0; x < ZBUFFER_WIDTH; x++) {
            file.put(Frame[y][x].r);
            file.put(Frame[y][x].g);
            file.put(Frame[y][x].b);
        }
    }

    file.close();
    std::cout << "Wrote color buffer to " << filename << std::endl;
}

void zbufferWritePGMDepth(const char* filename) {
    std::ofstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Error: Cannot write to " << filename << std::endl;
        return;
    }

    // PGM header (P5 = binary grayscale)
    file << "P5\n" << ZBUFFER_WIDTH << " " << ZBUFFER_HEIGHT << "\n255\n";

    // Write depth data
    // Convert so near=white (255), far=black (0) for better visualization
    for (int y = 0; y < ZBUFFER_HEIGHT; y++) {
        for (int x = 0; x < ZBUFFER_WIDTH; x++) {
            uint8_t depth_vis = 255 - Z[y][x];  // Invert: near is brighter
            file.put(depth_vis);
        }
    }

    file.close();
    std::cout << "Wrote depth buffer to " << filename << std::endl;
}

void zbufferDemo() {
    std::cout << "\n========================================\n";
    std::cout << "Z-Buffer Demo - Part B3\n";
    std::cout << "========================================\n";
    std::cout << "Rendering 3 overlapping triangles...\n";
    std::cout << "Resolution: 256x256\n";
    std::cout << "Algorithm: Barycentric rasterization with per-pixel depth test\n";
    std::cout << "========================================\n\n";

    // Clear buffers
    zbufferClear();

    // Define 3 overlapping triangles at different depths
    // Similar to the reference image layout

    // Triangle 1: Red (middle depth, z=0.5)
    // Top triangle
    zbufferDrawTriangle(
        40, 210, 0.5f, RGB(217, 59, 59),   // v0
        190, 220, 0.5f, RGB(217, 59, 59),  // v1
        120, 60, 0.5f, RGB(217, 59, 59)    // v2
    );

    // Triangle 2: Green (nearest, z=0.3)
    // Large triangle in middle
    zbufferDrawTriangle(
        30, 120, 0.3f, RGB(72, 168, 48),   // v0
        230, 140, 0.3f, RGB(72, 168, 48),  // v1
        120, 230, 0.3f, RGB(72, 168, 48)   // v2
    );

    // Triangle 3: Blue (farthest, z=0.7)
    // Bottom-right triangle
    zbufferDrawTriangle(
        60, 140, 0.7f, RGB(59, 95, 204),   // v0
        190, 70, 0.7f, RGB(59, 95, 204),   // v1
        210, 210, 0.7f, RGB(59, 95, 204)   // v2
    );

    std::cout << "Rendering complete!\n";
    std::cout << "Writing output files...\n\n";

    // Write output files
    zbufferWritePPMColor("outputs/zbuffer_color.ppm");
    zbufferWritePGMDepth("outputs/zbuffer_depth.pgm");

    std::cout << "\nNOTE: PPM/PGM files can be viewed with image viewers\n";
    std::cout << "      or converted to PNG using ImageMagick:\n";
    std::cout << "      convert zbuffer_color.ppm zbuffer_color.png\n";
    std::cout << "      convert zbuffer_depth.pgm zbuffer_depth.png\n";
    std::cout << "========================================\n\n";
}
