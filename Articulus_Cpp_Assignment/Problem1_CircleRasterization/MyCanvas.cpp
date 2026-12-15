#include "MyCanvas.h"
#include <cmath>
#include <algorithm>
#include <cstdlib>

namespace
{
    const int GRID_ROWS = 20;
    const int GRID_COLS = 20;
    const int GRID_MARGIN = 30;
    const unsigned char GRAY = 125;
}

MyCanvas::MyCanvas()
    : _dragging(false),
      _hasCircle(false),
      _centerX(0),
      _centerY(0),
      _radius(0.0f),
      _innerRadius(0.0f),
      _outerRadius(0.0f)
{
}

MyCanvas::~MyCanvas() {}

void MyCanvas::createGrid()
{
    _grid.clear();

    const float usableWidth = static_cast<float>(_width) - 2.0f * GRID_MARGIN;
    const float usableHeight = static_cast<float>(_height) - 2.0f * GRID_MARGIN;
    const float spacingX = usableWidth / (GRID_COLS - 1);
    const float spacingY = usableHeight / (GRID_ROWS - 1);

    for (int row = 0; row < GRID_ROWS; ++row) {
        for (int col = 0; col < GRID_COLS; ++col) {
            GridPoint point;
            point.x = static_cast<int>(std::lround(GRID_MARGIN + col * spacingX));
            point.y = static_cast<int>(std::lround(GRID_MARGIN + row * spacingY));
            point.selected = false;
            _grid.push_back(point);
        }
    }
}

void MyCanvas::resetCircleResult()
{
    for (std::size_t i = 0; i < _grid.size(); ++i)
        _grid[i].selected = false;

    _hasCircle = false;
    _radius = 0.0f;
    _innerRadius = 0.0f;
    _outerRadius = 0.0f;
}

void MyCanvas::updateRadius(int x, int y)
{
    const float dx = static_cast<float>(x - _centerX);
    const float dy = static_cast<float>(y - _centerY);
    _radius = std::sqrt(dx * dx + dy * dy);
}

void MyCanvas::drawGrid()
{
    for (std::size_t i = 0; i < _grid.size(); ++i) {
        if (_grid[i].selected)
            drawPoint(_grid[i].x, _grid[i].y, 20, 90, 230);
        else
            drawPoint(_grid[i].x, _grid[i].y, GRAY, GRAY, GRAY);
    }
}

void MyCanvas::rasterizeCircle()
{
    // Select the closest grid point in each angular sector. This creates
    // a reasonably continuous rasterized circumference without selecting
    // every point inside the circle.
    for (std::size_t i = 0; i < _grid.size(); ++i)
        _grid[i].selected = false;

    const int sectors = 72;
    std::vector<float> bestError(sectors, 1.0e30f);
    std::vector<int> bestIndex(sectors, -1);

    for (std::size_t i = 0; i < _grid.size(); ++i) {
        const float dx = static_cast<float>(_grid[i].x - _centerX);
        const float dy = static_cast<float>(_grid[i].y - _centerY);
        const float distance = std::sqrt(dx * dx + dy * dy);
        const float error = std::fabs(distance - _radius);

        float angle = std::atan2(dy, dx);
        if (angle < 0.0f) angle += 6.28318530718f;
        int sector = static_cast<int>(angle * sectors / 6.28318530718f);
        if (sector >= sectors) sector = sectors - 1;

        if (error < bestError[sector]) {
            bestError[sector] = error;
            bestIndex[sector] = static_cast<int>(i);
        }
    }

    _innerRadius = 1.0e30f;
    _outerRadius = 0.0f;
    int selectedCount = 0;

    // Ignore sectors whose nearest point is still far from the circumference.
    const float spacingX = (_width - 2.0f * GRID_MARGIN) / (GRID_COLS - 1.0f);
    const float spacingY = (_height - 2.0f * GRID_MARGIN) / (GRID_ROWS - 1.0f);
    const float tolerance = 0.75f * std::max(spacingX, spacingY);

    for (int sector = 0; sector < sectors; ++sector) {
        const int index = bestIndex[sector];
        if (index >= 0 && bestError[sector] <= tolerance &&
            !_grid[index].selected) {
            _grid[index].selected = true;
            const float dx = static_cast<float>(_grid[index].x - _centerX);
            const float dy = static_cast<float>(_grid[index].y - _centerY);
            const float distance = std::sqrt(dx * dx + dy * dy);
            _innerRadius = std::min(_innerRadius, distance);
            _outerRadius = std::max(_outerRadius, distance);
            ++selectedCount;
        }
    }

    if (selectedCount == 0) {
        _innerRadius = 0.0f;
        _outerRadius = 0.0f;
    }
    _hasCircle = true;
}

void MyCanvas::display()
{
    clear();

    // Rebuild after a resize so that the grid remains centered.
    if (_grid.size() != static_cast<std::size_t>(GRID_ROWS * GRID_COLS))
        createGrid();

    drawGrid();

    if (_dragging && _radius > 0.0f) {
        glLineWidth(3.0f);
        drawCircle(_centerX, _centerY,
                   static_cast<GLuint>(std::lround(_radius)), 20, 90, 230);
        glLineWidth(1.3f);
    } else if (_hasCircle) {
        if (_innerRadius > 0.0f && _outerRadius > 0.0f) {
            glLineWidth(1.2f);
            drawCircle(_centerX, _centerY,
                       static_cast<GLuint>(std::floor(_innerRadius)), 220, 40, 40);
            drawCircle(_centerX, _centerY,
                       static_cast<GLuint>(std::ceil(_outerRadius)), 220, 40, 40);
        }
        glLineWidth(3.0f);
        drawCircle(_centerX, _centerY,
                   static_cast<GLuint>(std::lround(_radius)), 20, 90, 230);
        glLineWidth(1.3f);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            resetCircleResult();
            _centerX = x;
            _centerY = y;
            _radius = 0.0f;
            _dragging = true;
        } else if (state == GLUT_UP && _dragging) {
            updateRadius(x, y);
            _dragging = false;
            if (_radius > 0.0f)
                rasterizeCircle();
        }
        refresh();
    }
}

void MyCanvas::onMouseMove(int x, int y)
{
    if (_dragging) {
        updateRadius(x, y);
        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int, int)
{
    if (key == 27) { // ESC closes the application
        std::exit(0);
    } else if (key == 'r' || key == 'R') {
        _dragging = false;
        resetCircleResult();
        refresh();
    }
}
