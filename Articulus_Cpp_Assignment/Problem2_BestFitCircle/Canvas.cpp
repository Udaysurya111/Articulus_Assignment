#include "Canvas.h"
#include <cmath>

std::unique_ptr<Canvas> Canvas::_instance;

Canvas::Canvas() : _width(0), _height(0) {}
Canvas::~Canvas() {}

void Canvas::clear() { glClear(GL_COLOR_BUFFER_BIT); }
void Canvas::swapBuffers() { glutSwapBuffers(); }
void Canvas::refresh() { glutPostRedisplay(); }

void Canvas::drawPoint(GLint cx, GLint cy, GLubyte red, GLubyte green, GLubyte blue) {
    glColor3ub(red, green, blue);
    glBegin(GL_POINTS);
    glVertex2f(cx + 0.5f, _height - cy + 0.5f);
    glEnd();
}

void Canvas::drawCircle(GLint cx, GLint cy, GLuint radius, GLubyte red, GLubyte green, GLubyte blue) {
    const int segments = 120;
    const double pi = std::acos(-1.0);
    glColor3ub(red, green, blue);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < segments; ++i) {
        const double angle = 2.0 * pi * i / segments;
        glVertex2d(cx + 0.5 + radius * std::cos(angle),
                   _height - cy + 0.5 + radius * std::sin(angle));
    }
    glEnd();
}

void Canvas::reshape(GLuint width, GLuint height) {
    _width = width; _height = height;
    glViewport(0, 0, _width, _height);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    gluOrtho2D(0, _width, 0, _height);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
}

Canvas& Canvas::GetInstance() { return *_instance; }
void Canvas::SetInstance(Canvas* instance) { _instance.reset(instance); }

static void DisplayCallback() { Canvas::GetInstance().display(); }
static void ReshapeCallback(int w, int h) { Canvas::GetInstance().reshape(w, h); }
static void MouseCallback(int b, int s, int x, int y) { Canvas::GetInstance().onMouseButton(b, s, x, y); }
static void KeyboardCallback(unsigned char k, int x, int y) { Canvas::GetInstance().onKeyboard(k, x, y); }

void Canvas::create(GLuint width, GLuint height, const std::string& title) {
    _width = width; _height = height;
    glutInitWindowSize(_width, _height);
    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE);
    glutCreateWindow(title.c_str());
    glDisable(GL_LIGHTING); glDisable(GL_DEPTH_TEST);
    glClearColor(1, 1, 1, 1);
    glEnable(GL_POINT_SMOOTH); glPointSize(8.0f);
    glEnable(GL_LINE_SMOOTH); glLineWidth(1.5f);
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    SetInstance(this);
    glutDisplayFunc(DisplayCallback);
    glutReshapeFunc(ReshapeCallback);
    glutKeyboardFunc(KeyboardCallback);
    glutMouseFunc(MouseCallback);
}
