#include "CircleFitter.h"
#include <cmath>
#include <algorithm>

namespace {
bool solve3x3(double a[3][4], double solution[3]) {
    // Gaussian elimination with partial pivoting.
    for (int col = 0; col < 3; ++col) {
        int pivot = col;
        for (int row = col + 1; row < 3; ++row)
            if (std::fabs(a[row][col]) > std::fabs(a[pivot][col])) pivot = row;

        double scale = 0.0;
        for (int row = col; row < 3; ++row)
            for (int j = col; j < 3; ++j)
                scale = std::max(scale, std::fabs(a[row][j]));

        if (scale == 0.0 || std::fabs(a[pivot][col]) < 1e-10 * scale)
            return false;

        if (pivot != col)
            for (int j = col; j < 4; ++j)
                std::swap(a[pivot][j], a[col][j]);

        for (int row = col + 1; row < 3; ++row) {
            const double factor = a[row][col] / a[col][col];
            for (int j = col; j < 4; ++j)
                a[row][j] -= factor * a[col][j];
        }
    }

    for (int row = 2; row >= 0; --row) {
        double value = a[row][3];
        for (int j = row + 1; j < 3; ++j)
            value -= a[row][j] * solution[j];
        if (std::fabs(a[row][row]) < 1e-12) return false;
        solution[row] = value / a[row][row];
    }
    return true;
}
}

bool CircleFitter::fit(const std::vector<Point2D>& points, Circle& result) {
    if (points.size() < 3) return false;

    // Translate points near their mean to improve numerical stability.
    double meanX = 0.0, meanY = 0.0;
    for (const auto& p : points) { meanX += p.x; meanY += p.y; }
    meanX /= points.size(); meanY /= points.size();

    double sx=0, sy=0, sxx=0, syy=0, sxy=0;
    double sz=0, sxz=0, syz=0;
    for (const auto& p : points) {
        const double x = p.x - meanX;
        const double y = p.y - meanY;
        const double z = -(x*x + y*y);
        sx += x; sy += y; sxx += x*x; syy += y*y; sxy += x*y;
        sz += z; sxz += x*z; syz += y*z;
    }

    double m[3][4] = {
        {sxx, sxy, sx, sxz},
        {sxy, syy, sy, syz},
        {sx,  sy,  static_cast<double>(points.size()), sz}
    };
    double coeff[3] = {0,0,0};
    if (!solve3x3(m, coeff)) return false;

    const double A = coeff[0], B = coeff[1], C = coeff[2];
    const double localX = -A / 2.0;
    const double localY = -B / 2.0;
    const double radiusSquared = (A*A + B*B) / 4.0 - C;

    if (!(radiusSquared > 0.0) || !std::isfinite(radiusSquared))
        return false;

    result.x = localX + meanX;
    result.y = localY + meanY;
    result.radius = std::sqrt(radiusSquared);
    return std::isfinite(result.x) && std::isfinite(result.y) &&
           std::isfinite(result.radius) && result.radius > 0.0;
}
