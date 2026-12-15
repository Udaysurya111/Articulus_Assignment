#ifndef MYCANVAS_H
#define MYCANVAS_H

#include "Canvas.h"
#include <vector>

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();

    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMove(int x, int y) override;

private:
    struct GridPoint
    {
        int x;
        int y;
        bool selected;
    };

    void createGrid();
    void resetCircleResult();
    void updateRadius(int x, int y);
    void rasterizeCircle();
    void drawGrid();

    std::vector<GridPoint> _grid;
    bool _dragging;
    bool _hasCircle;
    int _centerX;
    int _centerY;
    float _radius;
    float _innerRadius;
    float _outerRadius;
};

#endif // MYCANVAS_H
