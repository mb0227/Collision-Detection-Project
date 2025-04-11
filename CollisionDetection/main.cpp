#include <gl/glut.h> 
#include "app.h" 

GLfloat timeInterval = 20.0f;

extern Application* getApplication();
Application* app;

void display(void) {
    app->display();
}

void createWindow(const char* title) {
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(750, 600);
    glutCreateWindow(title);
}

void resize(int width, int height) {
    app->resize(width, height);
}


void TimerFunc(int value){
    app->update();
    glutTimerFunc(timeInterval, TimerFunc, 1);
}

int main(int argc, char* argv[]){
    glutInit(&argc, argv);
    app = getApplication();
    createWindow("Collision Detection & Response");
    glutDisplayFunc(display);
    glutReshapeFunc(resize);
	glutTimerFunc(timeInterval, TimerFunc, 0.7);
    app->initGraphics();
    glutMainLoop();
    delete app;
    return 0;
}