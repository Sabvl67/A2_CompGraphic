#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include "camera.h"
#include <iostream>

// Mode control: switch between different camera views
int viewMode = 1; // 1=custom camera, 0=default OpenGL camera

void drawCube() {
    // Draw a simple wireframe cube
    glutWireCube(1.0);
}

void drawColoredTriangle() {
    glBegin(GL_TRIANGLES);
    glColor3f(1.0f, 0.0f, 0.0f);  // Red
    glVertex3f(-0.5f, -0.5f, -2.0f);
    glColor3f(0.0f, 1.0f, 0.0f);  // Green
    glVertex3f(0.5f, -0.5f, -2.0f);
    glColor3f(0.0f, 0.0f, 1.0f);  // Blue
    glVertex3f(0.0f, 0.5f, -2.0f);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (viewMode == 1) {
        // B1: Custom camera using setCamera function
        // Eye at (4,3,2), looking at (1,1,1), up vector (0,1,0)
        setCamera(Vec3(4, 3, 2), Vec3(1, 1, 1), Vec3(0, 1, 0));
    } else {
        // Default OpenGL camera (for comparison - outputs/default.png)
        std::cout << "\n========================================\n";
        std::cout << "Default OpenGL Camera (gluLookAt)\n";
        std::cout << "========================================\n";
        std::cout << "Using: gluLookAt(4, 3, 2, 1, 1, 1, 0, 1, 0)\n";
        std::cout << "This is the baseline for outputs/default.png\n";
        std::cout << "========================================\n\n";

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        gluLookAt(4, 3, 2,    // eye
                  1, 1, 1,    // look at
                  0, 1, 0);   // up
    }

    // Draw a simple scene
    glColor3f(1.0f, 1.0f, 1.0f);
    drawCube();
    drawColoredTriangle();

    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case '1':
            viewMode = 1;  // Custom camera
            std::cout << "Switched to custom setCamera()\n";
            glutPostRedisplay();
            break;
        case '0':
            viewMode = 0;  // Default gluLookAt
            std::cout << "Switched to default gluLookAt()\n";
            glutPostRedisplay();
            break;
        case 'q':
        case 'Q':
        case 27:  // ESC
            exit(0);
            break;
    }
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / (double)h, 0.1, 100.0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("A2 - Custom Camera (B1)");

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutReshapeFunc(reshape);

    std::cout << "=== A2 Custom Camera Demo ===\n";
    std::cout << "Press '1' for custom setCamera()\n";
    std::cout << "Press '0' for default gluLookAt()\n";
    std::cout << "Press 'Q' or ESC to quit\n\n";

    glutMainLoop();
    return 0;
}
