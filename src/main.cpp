#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#endif
#include "camera.h"
#include "painter.h"
#include "zbuffer.h"
#include <iostream>

// Mode control: switch between different demos
// 1=custom camera, 0=default camera, 2=painter correct, 3=painter fail, 4=zbuffer
int viewMode = 1;
bool firstRun = true; // Flag to print matrix on first run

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
        setCamera(Vec3(4, 3, 2), Vec3(1, 1, 1), Vec3(0, 1, 0), firstRun);
        if (firstRun) firstRun = false;
        glColor3f(1.0f, 1.0f, 1.0f);
        drawCube();
        drawColoredTriangle();
    } else if (viewMode == 0) {
        // Default OpenGL camera (for comparison)
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        gluLookAt(4, 3, 2, 1, 1, 1, 0, 1, 0);
        glColor3f(1.0f, 1.0f, 1.0f);
        drawCube();
        drawColoredTriangle();
    } else if (viewMode == 2) {
        // B2: Painter's algorithm - correct case
        painterCorrectDemo();
    } else if (viewMode == 3) {
        // B2: Painter's algorithm - failure case
        painterFailDemo();
    } else if (viewMode == 4) {
        // B3: Z-buffer demo (off-screen rendering)
        static bool zbufferRendered = false;
        if (!zbufferRendered) {
            zbufferDemo();
            zbufferRendered = true;
            std::cout << "\n========================================\n";
            std::cout << "Z-buffer rendering complete!\n";
            std::cout << "========================================\n";
            std::cout << "Files created:\n";
            std::cout << "  - outputs/zbuffer_color.ppm\n";
            std::cout << "  - outputs/zbuffer_depth.pgm\n\n";
            std::cout << "Convert to PNG:\n";
            std::cout << "  convert outputs/zbuffer_color.ppm outputs/zbuffer_color.png\n";
            std::cout << "  convert outputs/zbuffer_depth.pgm outputs/zbuffer_depth.png\n";
            std::cout << "========================================\n\n";
        }

        // Display a message on screen
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0, 800, 0, 600, -1, 1);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        // Draw a simple indicator that rendering is done
        glColor3f(0.2f, 0.8f, 0.2f);
        glBegin(GL_QUADS);
        glVertex2f(200, 250);
        glVertex2f(600, 250);
        glVertex2f(600, 350);
        glVertex2f(200, 350);
        glEnd();

        // Reset to standard perspective for other modes
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(45.0, 800.0/600.0, 0.1, 100.0);
    }

    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case '1':
            if (viewMode != 1) {
                viewMode = 1;
                std::cout << "\n>>> Mode 1: Custom Camera (B1) <<<\n";
                firstRun = true;
                glutPostRedisplay();
            }
            break;
        case '0':
            if (viewMode != 0) {
                viewMode = 0;
                std::cout << "\n>>> Mode 0: Default Camera <<<\n";
                glutPostRedisplay();
            }
            break;
        case '2':
            if (viewMode != 2) {
                viewMode = 2;
                std::cout << "\n>>> Mode 2: Painter's Algorithm - CORRECT (outputs/painter_correct.png) <<<\n";
                glutPostRedisplay();
            }
            break;
        case '3':
            if (viewMode != 3) {
                viewMode = 3;
                std::cout << "\n>>> Mode 3: Painter's Algorithm - FAIL (outputs/painter_fail.png) <<<\n";
                glutPostRedisplay();
            }
            break;
        case '4':
            if (viewMode != 4) {
                viewMode = 4;
                std::cout << "\n>>> Mode 4: Z-Buffer Demo (B3) <<<\n";
                std::cout << "Generating zbuffer_color.ppm and zbuffer_depth.pgm...\n";
                glutPostRedisplay();
            }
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

    std::cout << "=== A2 Demo Program ===\n";
    std::cout << "Press '0' - Default camera\n";
    std::cout << "Press '1' - Custom setCamera() (B1)\n";
    std::cout << "Press '2' - Painter correct (B2)\n";
    std::cout << "Press '3' - Painter fail (B2)\n";
    std::cout << "Press '4' - Z-Buffer demo (B3)\n";
    std::cout << "Press 'Q' or ESC to quit\n\n";

    glutMainLoop();
    return 0;
}
