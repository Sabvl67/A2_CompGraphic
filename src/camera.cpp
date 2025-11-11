#include "camera.h"
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <iostream>

void setCamera(Vec3 eye, Vec3 look, Vec3 up) {
    // Step 1: Compute the viewing direction (l vector)
    // l = normalize(look - eye)
    Vec3 l = (look - eye).normalize();

    // Step 2: Compute the right vector (r vector)
    // r = normalize(l × up)
    Vec3 r = l.cross(up).normalize();

    // Step 3: Compute the true up vector (u vector)
    // u = normalize(r × l)
    Vec3 u = r.cross(l).normalize();

    // Step 4: Construct the 4x4 ModelView matrix
    // The matrix transforms from world coordinates to camera coordinates
    // Column-major order for OpenGL
    float matrix[16] = {
        r.x,  u.x, -l.x, 0.0f,  // Column 0
        r.y,  u.y, -l.y, 0.0f,  // Column 1
        r.z,  u.z, -l.z, 0.0f,  // Column 2
        -r.dot(eye), -u.dot(eye), l.dot(eye), 1.0f  // Column 3 (translation)
    };

    // Step 5: Apply the matrix using glLoadMatrixf
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(matrix);

    // Console output for assignment deliverable
    std::cout << "\n========================================\n";
    std::cout << "Custom Camera (setCamera) - Part B1\n";
    std::cout << "========================================\n";
    std::cout << "Input Parameters:\n";
    std::cout << "  Eye position:  (" << eye.x << ", " << eye.y << ", " << eye.z << ")\n";
    std::cout << "  Look-at point: (" << look.x << ", " << look.y << ", " << look.z << ")\n";
    std::cout << "  Up vector:     (" << up.x << ", " << up.y << ", " << up.z << ")\n\n";

    std::cout << "Computed Camera Basis Vectors:\n";
    std::cout << "  l (viewing direction): (" << l.x << ", " << l.y << ", " << l.z << ")\n";
    std::cout << "  r (right):             (" << r.x << ", " << r.y << ", " << r.z << ")\n";
    std::cout << "  u (up):                (" << u.x << ", " << u.y << ", " << u.z << ")\n\n";

    std::cout << "4x4 ModelView Matrix (row-major display):\n";
    std::cout << "┌                                                   ┐\n";
    for (int i = 0; i < 4; i++) {
        std::cout << "│ ";
        for (int j = 0; j < 4; j++) {
            float val = matrix[j*4 + i];
            std::cout.width(10);
            std::cout.precision(6);
            std::cout << std::fixed << val;
            if (j < 3) std::cout << "  ";
        }
        std::cout << " │\n";
    }
    std::cout << "└                                                   ┘\n";
    std::cout << "\nNote: This matrix can be compared with Part A viewing matrix.\n";
    std::cout << "========================================\n\n";
}
