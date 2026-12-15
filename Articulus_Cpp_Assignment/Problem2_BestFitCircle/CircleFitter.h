#ifndef CIRCLE_FITTER_H
#define CIRCLE_FITTER_H

#include <vector>

struct Point2D {
    double x;
    double y;
};

struct Circle {
    double x;
    double y;
    double radius;
};

class CircleFitter {
public:
    // Algebraic least-squares fit. Returns false for insufficient or degenerate data.
    static bool fit(const std::vector<Point2D>& points, Circle& result);
};
#endif
