#include "Canvas.h"
#include <cmath>

std::unique_ptr<Canvas> Canvas::_instance;

Canvas::Canvas() : _width(0), _height(0) {}
Canvas::~Canvas() {}

void Canvas::clear()
{
    glClear(GL_COLOR_BUFFER_BIT);
}

void Canvas::swapBuffers()
{
    glutSwapBuffers();
}

void Canvas::drawPoint(GLint cx, GLint cy, GLubyte red, GLubyte green, GLubyte blue)
{
    const GLint openGLY = static_cast<GLint>(_height) - cy;
    glColor3ub(red, green, blue);
    glBegin(GL_POINTS);
    glVertex2f(static_cast<GLfloat>(cx) + 0.5f,
               static_cast<GLfloat>(openGLY) + 0.5f);
    glEnd();
}

void Canvas::drawCircle(GLint cx, GLint cy, GLuint radius,
                        GLubyte red, GLubyte green, GLubyte blue)
{
    if (radius == 0) return;

    const int slices = 120;
    const GLfloat pi = 3.14159265358979323846f;
    const GLfloat openGLY = static_cast<GLfloat>(_height) - cy;

    glColor3ub(red, green, blue);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < slices; ++i) {
        const GLfloat angle = (2.0f * pi * i) / slices;
        glVertex2f(cx + 0.5f + radius * std::cos(angle),
                   openGLY + 0.5f + radius * std::sin(angle));
    }
    glEnd();
}

void Canvas::refresh()
{
    glutPostRedisplay();
}

void Canvas::reshape(GLuint width, GLuint height)
{
    _width = width;
    _height = height;
    glViewport(0, 0, static_cast<GLsizei>(_width), static_cast<GLsizei>(_height));
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, _width, 0, _height);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

Canvas& Canvas::GetInstance()
{
    return *_instance;
}

void Canvas::SetInstance(Canvas* instance)
{
    _instance.reset(instance);
}

static void DisplayFunc()
{
    Canvas::GetInstance().display();
}

static void ReshapeFunc(int width, int height)
{
    Canvas::GetInstance().reshape(static_cast<GLuint>(width),
                                  static_cast<GLuint>(height));
}

static void MouseFunc(int button, int state, int x, int y)
{
    Canvas::GetInstance().onMouseButton(button, state, x, y);
}

static void MotionFunc(int x, int y)
{
    Canvas::GetInstance().onMouseMove(x, y);
}

static void KeyboardFunc(unsigned char key, int x, int y)
{
    Canvas::GetInstance().onKeyboard(key, x, y);
}

void Canvas::create(GLuint width, GLuint height, const std::string& title)
{
    const GLfloat background[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    _width = width;
    _height = height;

    glutInitWindowSize(static_cast<int>(_width), static_cast<int>(_height));
    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE);
    glutCreateWindow(title.c_str());

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glClearColor(background[0], background[1], background[2], background[3]);
    glEnable(GL_POINT_SMOOTH);
    glPointSize(8.0f);
    glEnable(GL_LINE_SMOOTH);
    glLineWidth(1.3f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glutDisplayFunc(DisplayFunc);
    glutReshapeFunc(ReshapeFunc);
    glutKeyboardFunc(KeyboardFunc);
    glutMouseFunc(MouseFunc);
    glutMotionFunc(MotionFunc);

    SetInstance(this);
}
