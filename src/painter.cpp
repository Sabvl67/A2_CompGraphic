#include "painter.h"
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <algorithm>
#include <iostream>

void renderPainter(std::vector<Triangle3D>& triangles, bool showDebug) {
    // PAINTER'S ALGORITHM IMPLEMENTATION
    // Step 1: Sort triangles by average z-depth (far to near)
    // Note: More negative z = farther from camera in OpenGL coordinates
    std::sort(triangles.begin(), triangles.end(),
              [](const Triangle3D& a, const Triangle3D& b) {
                  return a.avgZ() < b.avgZ();  // Sort far to near (smaller z first)
              });

    if (showDebug) {
        std::cout << "\n========================================\n";
        std::cout << "Painter's Algorithm - Part B2\n";
        std::cout << "========================================\n";
        std::cout << "Sorted triangles (back to front):\n";
        for (size_t i = 0; i < triangles.size(); i++) {
            std::cout << "  Triangle " << (i + 1)
                      << ": avgZ = " << triangles[i].avgZ()
                      << ", color = (" << triangles[i].color.r
                      << ", " << triangles[i].color.g
                      << ", " << triangles[i].color.b << ")\n";
        }
        std::cout << "========================================\n\n";
    }

    // Step 2: Draw triangles in sorted order (back to front)
    // Disable depth testing - painter's algorithm handles visibility
    glDisable(GL_DEPTH_TEST);

    for (const auto& tri : triangles) {
        glColor3f(tri.color.r, tri.color.g, tri.color.b);
        glBegin(GL_TRIANGLES);
        glVertex3f(tri.v0.x, tri.v0.y, tri.v0.z);
        glVertex3f(tri.v1.x, tri.v1.y, tri.v1.z);
        glVertex3f(tri.v2.x, tri.v2.y, tri.v2.z);
        glEnd();
    }

    glEnable(GL_DEPTH_TEST);
}

void painterCorrectDemo() {
    std::cout << "\n========================================\n";
    std::cout << "PAINTER CORRECT DEMO\n";
    std::cout << "========================================\n";
    std::cout << "3 non-intersecting triangles at z = -5, -6, -7\n";
    std::cout << "Expected order: Blue (z=-7) -> Green (z=-6) -> Red (z=-5)\n";
    std::cout << "========================================\n\n";

    // Setup orthographic projection for 2D-like view
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-2, 2, -2, 2, 0.1, 20);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(0, 0, 0,   // eye at origin
              0, 0, -1,  // looking down -z axis
              0, 1, 0);  // up is +y

    // Create 3 overlapping triangles at different depths
    // Similar to the reference image layout
    std::vector<Triangle3D> triangles;

    // Blue triangle (farthest, z = -7)
    // Bottom triangle in the stack
    triangles.push_back(Triangle3D(
        Vertex3D(-0.8f, -0.8f, -7.0f),
        Vertex3D(0.6f, -0.8f, -7.0f),
        Vertex3D(-0.1f, 0.2f, -7.0f),
        Color(0.23f, 0.37f, 0.80f)  // Blue
    ));

    // Green triangle (middle, z = -6)
    // Middle triangle
    triangles.push_back(Triangle3D(
        Vertex3D(-0.9f, -0.6f, -6.0f),
        Vertex3D(0.5f, -0.2f, -6.0f),
        Vertex3D(-0.4f, 0.8f, -6.0f),
        Color(0.28f, 0.66f, 0.19f)  // Green
    ));

    // Red triangle (nearest, z = -5)
    // Top triangle - should overlap the others
    triangles.push_back(Triangle3D(
        Vertex3D(-0.4f, -0.3f, -5.0f),
        Vertex3D(0.8f, -0.3f, -5.0f),
        Vertex3D(0.2f, 0.9f, -5.0f),
        Color(0.85f, 0.23f, 0.23f)  // Red
    ));

    renderPainter(triangles, true);
}

void painterFailDemo() {
    std::cout << "\n========================================\n";
    std::cout << "PAINTER FAILURE DEMO\n";
    std::cout << "========================================\n";
    std::cout << "Intersecting triangles demonstration\n";
    std::cout << "Problem: When triangles intersect in 3D space,\n";
    std::cout << "         no single sorting order is correct.\n";
    std::cout << "         This causes visible overpaint artifacts.\n";
    std::cout << "========================================\n\n";

    // IMPORTANT COMMENT FOR DELIVERABLE:
    // The Painter's Algorithm FAILS when polygons intersect because:
    // 1. It sorts by average z-depth, assuming each polygon is entirely
    //    in front of or behind other polygons.
    // 2. When polygons intersect, parts of one polygon may be in front
    //    while other parts are behind another polygon.
    // 3. No single drawing order can correctly represent this relationship.
    // 4. Result: Incorrect occlusion - you'll see artifacts where a polygon
    //    that should be partially behind is drawn completely on top (or vice versa).
    //
    // Solution: Use Z-buffer algorithm (Part B3) which tests depth per-pixel.

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-2, 2, -2, 2, 0.1, 20);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(0, 0, 0,
              0, 0, -1,
              0, 1, 0);

    std::vector<Triangle3D> triangles;

    // Create intersecting triangles that demonstrate the failure
    // These triangles overlap in 3D space - no correct sort order exists

    // Large green triangle (spans multiple depths)
    triangles.push_back(Triangle3D(
        Vertex3D(-1.2f, -0.8f, -5.5f),  // Near
        Vertex3D(0.8f, 0.2f, -7.5f),    // Far
        Vertex3D(-0.5f, 1.0f, -6.5f),   // Medium
        Color(0.28f, 0.66f, 0.19f)      // Green
    ));

    // Blue triangle (overlaps with green)
    triangles.push_back(Triangle3D(
        Vertex3D(-1.0f, -1.0f, -6.8f),
        Vertex3D(-0.3f, -0.5f, -5.8f),
        Vertex3D(-0.7f, 0.3f, -6.3f),
        Color(0.23f, 0.37f, 0.80f)      // Blue
    ));

    // Red triangle (intersects both)
    triangles.push_back(Triangle3D(
        Vertex3D(-0.2f, -0.9f, -7.2f),
        Vertex3D(0.9f, -0.7f, -6.0f),
        Vertex3D(0.4f, 0.5f, -6.5f),
        Color(0.85f, 0.23f, 0.23f)      // Red
    ));

    // Dark blue (small, shows overpaint issue)
    triangles.push_back(Triangle3D(
        Vertex3D(0.4f, 0.3f, -5.5f),
        Vertex3D(0.9f, 0.5f, -6.8f),
        Vertex3D(0.7f, 0.9f, -6.0f),
        Color(0.15f, 0.25f, 0.60f)      // Dark blue
    ));

    renderPainter(triangles, true);
}
