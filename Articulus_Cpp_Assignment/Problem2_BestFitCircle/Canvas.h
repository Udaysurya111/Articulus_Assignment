#ifndef CANVAS_H
#define CANVAS_H

#include <string>
#include <memory>
#include <GL/freeglut.h>

class Canvas {
public:
    virtual ~Canvas();
    void create(GLuint width, GLuint height, const std::string& title);
    void reshape(GLuint width, GLuint height);
    virtual void display() = 0;
    virtual void onKeyboard(unsigned char key, int x, int y) = 0;
    virtual void onMouseButton(int button, int state, int x, int y) = 0;
    static Canvas& GetInstance();

protected:
    Canvas();
    Canvas(const Canvas&) = delete;
    Canvas& operator=(const Canvas&) = delete;
    void refresh();
    void clear();
    void swapBuffers();
    void drawPoint(GLint cx, GLint cy, GLubyte red, GLubyte green, GLubyte blue);
    void drawCircle(GLint cx, GLint cy, GLuint radius, GLubyte red, GLubyte green, GLubyte blue);
    static void SetInstance(Canvas* instance);

    GLuint _width, _height;
    static std::unique_ptr<Canvas> _instance;
};
#endif
