#include "MyCanvas.h"

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    MyCanvas canvas;
    canvas.create(500, 500, "Articulus - Circle Rasterization");

    glutMainLoop();
    return 0;
}
