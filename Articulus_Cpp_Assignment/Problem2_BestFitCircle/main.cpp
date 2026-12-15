#include "MyCanvas.h"

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    MyCanvas* canvas = new MyCanvas();
    canvas->create(500, 500, "Articulus - Problem 2: Best-Fit Circle");
    glutMainLoop();
    return 0;
}
