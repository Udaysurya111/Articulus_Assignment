#ifndef MY_CANVAS_H
#define MY_CANVAS_H

#include "Canvas.h"
#include "CircleFitter.h"
#include <vector>

class MyCanvas : public Canvas {
public:
    MyCanvas();
    ~MyCanvas() override;
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;

private:
    struct GridPoint {
        int x, y;
        bool selected;
    };

    void buildGrid();
    int findNearestPoint(int x, int y) const;
    void clearSelection();

    std::vector<GridPoint> _grid;
    bool _hasCircle;
    Circle _fittedCircle;
};
#endif
