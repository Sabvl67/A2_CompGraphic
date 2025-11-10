#include <GL/glut.h>      // Or use GLFW if preferred
#include "camera.h"
#include "painter.h"
#include "zbuffer.h"
#include <vector>

int mode = 1; // 1=custom camera, 2=painter, 3=zbuffer

void drawSimpleScene(){
    glBegin(GL_TRIANGLES);
    glColor3f(1,0,0); glVertex3f(-0.5f,-0.5f,-2.0f);
    glColor3f(0,1,0); glVertex3f( 0.5f,-0.5f,-2.0f);
    glColor3f(0,0,1); glVertex3f( 0.0f, 0.5f,-2.0f);
    glEnd();
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    if(mode==1){
        // B1: custom camera
        setCamera({4,3,2},{1,1,1},{0,1,0});
        drawSimpleScene();
    } else if(mode==2){
        // B2: painter demo
        std::vector<Tri3> tris = {
            {{{-1,-1,-7},{ 1,-1,-7},{0, 1,-7}}, {0.23f,0.37f,0.80f}},
            {{{-0.8f,-1,-6},{1.2f,-1,-6},{0.2f,1,-6}}, {0.28f,0.66f,0.19f}},
            {{{-0.6f,-1,-5},{0.9f,-1,-5},{0.1f,1,-5}}, {0.85f,0.23f,0.23f}}
        };
        renderPainterDemo(tris);
    } else if(mode==3){
        // B3: z-buffer off-screen demo (writes PPM/PGM files)
        zbufferClear();
        zbufferDrawTriangle(40,210,180, {217,59,59},
                            190,220,180, {217,59,59},
                            120, 60,180, {217,59,59});
        zbufferDrawTriangle(30,120,120, {72,168,48},
                            230,140,120, {72,168,48},
                            120,230,120, {72,168,48});
        zbufferDrawTriangle(60,140, 60, {59,95,204},
                            190, 70, 60, {59,95,204},
                            210,210, 60, {59,95,204});
        zbufferWritePNGColor("outputs/zbuffer_color.ppm");
        zbufferWritePNGDepth("outputs/zbuffer_depth.pgm");
    }
    glutSwapBuffers();
}

int main(int argc,char**argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGBA|GLUT_DEPTH);
    glutInitWindowSize(800,600);
    glutCreateWindow("A2 Demo (C++14)");
    glEnable(GL_DEPTH_TEST);
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
