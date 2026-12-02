
#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>

float carX = -100;
int lightState = 0;
int counter = 0;
bool paused = false;

void drawCircle(float x, float y, float r)
{
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= 360; i++)
    {
        float a = i * 3.1416f / 180;
        glVertex2f(x + r * cos(a), y + r * sin(a));
    }
    glEnd();
}

void drawCar()
{

    glColor3f(0, 0, 1);
    glBegin(GL_QUADS);
    glVertex2f(carX, 240);
    glVertex2f(carX + 100, 240);
    glVertex2f(carX + 100, 280);
    glVertex2f(carX, 280);
    glEnd();


    glColor3f(0, 0.7f, 1);
    glBegin(GL_QUADS);
    glVertex2f(carX + 20, 280);
    glVertex2f(carX + 80, 280);
    glVertex2f(carX + 70, 310);
    glVertex2f(carX + 30, 310);
    glEnd();


    glColor3f(0, 0, 0);
    drawCircle(carX + 25, 235, 12);
    drawCircle(carX + 75, 235, 12);
}

void drawRoad()
{
    glColor3f(0.25f, 0.25f, 0.25f);
    glBegin(GL_QUADS);
    glVertex2f(0, 200);
    glVertex2f(800, 200);
    glVertex2f(800, 360);
    glVertex2f(0, 360);
    glEnd();


    glColor3f(1, 1, 1);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(0, 280);
    glVertex2f(800, 280);
    glEnd();


    glLineWidth(4);
    glBegin(GL_LINES);
    glVertex2f(560, 200);
    glVertex2f(560, 360);
    glEnd();
}

void drawTrafficLight()
{

    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(650, 360);
    glVertex2f(665, 360);
    glVertex2f(665, 510);
    glVertex2f(650, 510);
    glEnd();


    glColor3f(0, 0, 0);
    glBegin(GL_QUADS);
    glVertex2f(625, 420);
    glVertex2f(690, 420);
    glVertex2f(690, 520);
    glVertex2f(625, 520);
    glEnd();


    if (lightState == 2) glColor3f(1, 0, 0);
    else                 glColor3f(0.3f, 0, 0);
    drawCircle(657, 500, 13);


    if (lightState == 1) glColor3f(1, 1, 0);
    else                 glColor3f(0.3f, 0.3f, 0);
    drawCircle(657, 470, 13);


    if (lightState == 0) glColor3f(0, 1, 0);
    else                 glColor3f(0, 0.3f, 0);
    drawCircle(657, 440, 13);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);


    glColor3f(0.3f, 0.7f, 0.3f);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(800, 0);
    glVertex2f(800, 200);
    glVertex2f(0, 200);
    glEnd();

    drawRoad();
    drawTrafficLight();
    drawCar();

    glutSwapBuffers();
}

void update(int value)
{
    if (!paused)
    {
        counter++;
        if (counter >= 450) counter = 0;


        if (counter < 200)      lightState = 0;
        else if (counter < 250) lightState = 1;
        else                    lightState = 2;


        float front = carX + 100;
        bool pastLine = front > 560;
        bool canAdvance = (front + 3 <= 560);

        if (lightState == 0 || pastLine || canAdvance)
            carX += 3;

        if (carX > 850)
            carX = -100;
    }

    glutPostRedisplay();
    glutTimerFunc(30, update, 0);
}

void keyboard(unsigned char key, int x, int y)
{
    if (key == ' ')
        paused = !paused;

    if (key == 'r' || key == 'R')
    {
        carX = -100;
        counter = 0;
        lightState = 0;
        paused = false;
    }

    if (key == 27)
        exit(0);

    glutPostRedisplay();
}

void init()
{
    glClearColor(0.5f, 0.8f, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 800, 0, 600);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("2D Traffic Management System");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(30, update, 0);

    glutMainLoop();
    return 0;
}
