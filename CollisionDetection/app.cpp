#include "app.h" 
#include <GL/glut.h>

void Application::initGraphics(){
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
}

void Application::display(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


void Application::update(){
    glutPostRedisplay();
}

void Application::resize(int width, int height){
    GLfloat nRange = 500.0f;

    if (height == 0) height = 1;
    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    if (width <= height)
        glOrtho(-nRange, nRange, -nRange * height / width, nRange * height / width, -nRange, nRange);
    else
        glOrtho(-nRange * width / height, nRange * width / height, -nRange, nRange, -nRange, nRange);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}
