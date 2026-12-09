#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <stdlib.h>
#include <windows.h>
#include <math.h>

// !Function declarations ==>prototype
//* just say to compiler i will use this function name
void display();
void reshape(int w, int h);
void timer(int v);
void keyboard(unsigned char key, int x, int y);
void special(int key, int x, int y);
void mouse(int button, int state, int x, int y);

float shipX = -10;
float sunY = 12;
float sunDir = 0.05;
bool sunMove = true;
int houseColor = 0;
bool fullScreen = false;

void init()
{
    glClearColor(0.5, 0.8, 1.0, 1.0);
}
//! Circle function
// Circle function ==> used in dore hand and sun and tree
void circle(float cx, float cy, float r)
{
    glBegin(GL_POLYGON);
    // to loop form 0 to 360 deg
    for (int i = 0; i <= 360; i++)
    {
        float angle = i * 3.14 / 180; // convert deg i to redis
        glVertex2f(cx + r * cos(angle), cy + r * sin(angle));
    }
    glEnd();
}

//! House function

//  location on  x    color r     green    blue
void house(float x, float r, float g, float b)
{
    glPushMatrix();
    // x because we have two houses
    glTranslatef(x, 0, 0);

    glColor3f(r, g, b);
    glRectf(0, 7, 6, 13);

    glColor3f(0.4, 0.1, 0.1);
    glBegin(GL_TRIANGLES);
    glVertex2f(-1, 13);
    glVertex2f(7, 13);
    glVertex2f(3, 16);
    glEnd();
    // two windows with colors
    glColor3f(0.6, 0.9, 1.0);
    glRectf(0.8, 10.2, 2.4, 11.8);
    glRectf(3.6, 10.2, 5.2, 11.8);

    glColor3f(0.0, 0.0, 0.0);
    glBegin(GL_LINES);
    glVertex2f(1.6, 10.2);
    glVertex2f(1.6, 11.8);
    glVertex2f(0.8, 11.0);
    glVertex2f(2.4, 11.0);
    glVertex2f(4.4, 10.2);
    glVertex2f(4.4, 11.8);
    glVertex2f(3.6, 11.0);
    glVertex2f(5.2, 11.0);
    glEnd();
    // door
    glColor3f(0.4, 0.2, 0.05);
    glRectf(2.2, 7, 3.8, 9.6);

    glColor3f(1.0, 0.85, 0.0);
    circle(3.5, 8.2, 0.12);

    glPopMatrix();
}

// Display function
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // Amina khalil (sun)
    glColor3f(1.0, 0.9, 0.0);
    circle(9, sunY, 2.5);

    // Sea
    glColor3f(0.0, 0.3, 0.8);
    glRectf(-20, -20, 20, -2);

    // Beach
    glColor3f(0.9, 0.8, 0.5);
    glRectf(-20, -2, 20, 4);

    // Green road
    glColor3f(0.1, 0.6, 0.1);
    glRectf(-20, 4, 20, 7);

    // Tree
    glColor3f(0.4, 0.2, 0.1);
    glRectf(16, 4, 18, 8);
    glColor3f(0.0, 0.35, 0.0);
    circle(17, 9.5, 2.5);

    // Houses
    if (houseColor == 0)
        house(-18, 0.8, 0.3, 0.2);
    else
        house(-18, 0.3, 0.3, 0.8);

    if (houseColor == 0)
        house(-10, 0.9, 0.6, 0.2);
    else
        house(-10, 0.2, 0.7, 0.4);

    // Obelisk (المسلة)
    glColor3f(0.7, 0.7, 0.7);
    glBegin(GL_POLYGON);
    glVertex2f(0, 7);
    glVertex2f(2, 7);
    glVertex2f(1.5, 15);
    glVertex2f(0.5, 15);
    glEnd();
    glColor3f(0.9, 0.8, 0.3);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.5, 15);
    glVertex2f(1.5, 15);
    glVertex2f(1.0, 16.5);
    glEnd();

    // Pyramid
    glColor3f(1.0, 0.85, 0.0);
    glBegin(GL_TRIANGLES);
    glVertex2f(5, 7);
    glVertex2f(13, 7);
    glVertex2f(9, 14);
    glEnd();

    // Ship and flag
    glPushMatrix();
    glTranslatef(shipX, 0, 0);

    glColor3f(0.4, 0.2, 0.1);
    glRectf(0, -6, 6, -3);

    glColor3f(0.0, 0.0, 0.0);
    glBegin(GL_LINES);
    glVertex2f(3, -3);
    glVertex2f(3, 2);
    glEnd();

    glColor3f(0.8, 0.0, 0.0);
    glRectf(3, 1, 6, 2);
    glColor3f(1.0, 1.0, 1.0);
    glRectf(3, 0, 6, 1);
    glColor3f(0.0, 0.0, 0.0);
    glRectf(3, -1, 6, 0);

    glPopMatrix();

    glFlush();
}

//! Timer function
//*(sun animation)
void timer(int v)
{
    if (sunMove)
    {
        sunY += sunDir;
        if (sunY > 17 || sunY < 11)
            sunDir = -sunDir;
    }
    glutPostRedisplay(); // redisplay the seen with sun movement
    glutTimerFunc(30, timer, 0);
}

// Keyboard function
void keyboard(unsigned char key, int x, int y)
{
    //start / stop the sun
    if (key == ' ')
        sunMove = !sunMove;

    // R: reset the scene
    if (key == 'r' || key == 'R')
    {
        shipX = -10;
        sunY = 12;
        sunDir = 0.05;
        sunMove = true;
        houseColor = 0;
        glutPostRedisplay();
    }

    // F: full screen
    if (key == 'f' || key == 'F')
    {
        fullScreen = !fullScreen;
        if (fullScreen)
        {
            glutFullScreen();
        }
        else
        {
            glutReshapeWindow(1200, 800);
            glutPositionWindow(200, 0);
        }
    }
}

// Arrow keys function (move the ship)
void special(int key, int x, int y)
{
    if (key == GLUT_KEY_RIGHT )
        shipX += 0.5;
    if (key == GLUT_KEY_LEFT)
        shipX -= 0.5;
    glutPostRedisplay();
}

// Mouse function (change houses color)
void mouse(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        if (houseColor == 0)
            houseColor++;
        else
            houseColor--;

        glutPostRedisplay();
    }
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB);
    glutInitWindowPosition(200, 0);
    glutInitWindowSize(1200, 800);
    glutCreateWindow("241001711");
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(special);
    glutMouseFunc(mouse);
    glutTimerFunc(30, timer, 0);
    init();
    glutMainLoop();
}

void reshape(int w, int h)
{
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-20, 20, -20, 20);
    glMatrixMode(GL_MODELVIEW);
}
