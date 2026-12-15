#include "MyCanvas.h"
#include <iostream>
#include <cmath>
#include <cstdlib>

namespace {
const int GRID_ROWS = 20;
const int GRID_COLS = 20;
const int MARGIN = 45;
const int CLICK_TOLERANCE = 11;
const GLubyte GRAY = 145;
}

MyCanvas::MyCanvas() : _hasCircle(false) {}
MyCanvas::~MyCanvas() {}

void MyCanvas::buildGrid() {
    _grid.clear();
    const double stepX = (_width - 2.0 * MARGIN) / (GRID_COLS - 1);
    const double stepY = (_height - 2.0 * MARGIN) / (GRID_ROWS - 1);
    for (int row = 0; row < GRID_ROWS; ++row) {
        for (int col = 0; col < GRID_COLS; ++col) {
            GridPoint p;
            p.x = static_cast<int>(std::lround(MARGIN + col * stepX));
            p.y = static_cast<int>(std::lround(MARGIN + row * stepY));
            p.selected = false;
            _grid.push_back(p);
        }
    }
}

int MyCanvas::findNearestPoint(int x, int y) const {
    int bestIndex = -1;
    double bestDistanceSquared = CLICK_TOLERANCE * CLICK_TOLERANCE;
    for (std::size_t i = 0; i < _grid.size(); ++i) {
        const double dx = x - _grid[i].x;
        const double dy = y - _grid[i].y;
        const double d2 = dx*dx + dy*dy;
        if (d2 <= bestDistanceSquared) {
            bestDistanceSquared = d2;
            bestIndex = static_cast<int>(i);
        }
    }
    return bestIndex;
}

void MyCanvas::display() {
    clear();
    if (_grid.size() != GRID_ROWS * GRID_COLS) buildGrid();

    for (const auto& p : _grid) {
        if (p.selected) drawPoint(p.x, p.y, 25, 90, 220);
        else drawPoint(p.x, p.y, GRAY, GRAY, GRAY);
    }

    if (_hasCircle) {
        glLineWidth(2.8f);
        const int radius = static_cast<int>(std::lround(_fittedCircle.radius));
        if (radius > 0)
            drawCircle(static_cast<int>(std::lround(_fittedCircle.x)),
                       static_cast<int>(std::lround(_fittedCircle.y)),
                       static_cast<GLuint>(radius), 20, 90, 220);
        glLineWidth(1.5f);
    }
    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        if (_grid.size() != GRID_ROWS * GRID_COLS) buildGrid();
        const int index = findNearestPoint(x, y);
        if (index >= 0) {
            _grid[index].selected = !_grid[index].selected;
            _hasCircle = false;
        }
        refresh();
    }
}

void MyCanvas::clearSelection() {
    for (auto& p : _grid) p.selected = false;
    _hasCircle = false;
}

void MyCanvas::onKeyboard(unsigned char key, int, int) {
    if (key == 'c' || key == 'C') {
        clearSelection();
        std::cout << "Grid cleared. Select points, then press G to fit a circle.\n";
    } else if (key == 'g' || key == 'G') {
        std::vector<Point2D> selected;
        for (const auto& p : _grid)
            if (p.selected) selected.push_back({static_cast<double>(p.x), static_cast<double>(p.y)});

        if (selected.size() < 3) {
            _hasCircle = false;
            std::cout << "Select at least 3 points before fitting a circle.\n";
        } else if (CircleFitter::fit(selected, _fittedCircle)) {
            _hasCircle = true;
            std::cout << "Best-fit circle: center=(" << _fittedCircle.x << ", "
                      << _fittedCircle.y << "), radius=" << _fittedCircle.radius << "\n";
        } else {
            _hasCircle = false;
            std::cout << "Cannot fit a stable circle. Points may be collinear or nearly collinear.\n";
        }
        refresh();
    } else if (key == 27) {
        std::exit(0);
    }
}
