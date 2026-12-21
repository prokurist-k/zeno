#include "line.h"
#include "math/point.h"
#include <cmath>
#include <utility>
#include <vector>

namespace Raster
{
std::vector<SPointInt> LineHorizontal(SPointInt start, SPointInt end)
{
    std::vector<SPointInt> points;

    if (start.x > end.x)
    {
        std::swap(start, end);
    }

    int dx = end.x - start.x;
    int dy = end.y - start.y;

    const int dir = dy < 0 ? -1 : 1;
    dy *= dir;

    int y = start.y;
    int p = 2 * dy - dx;

    for (int i = 0; i <= dx; ++i)
    {
        points.emplace_back(start.x + i, y);
        if (p >= 0)
        {
            y += dir;
            p = p - 2 * dx;
        }
        p = p + 2 * dy;
    }

    return points;
}
std::vector<SPointInt> LineVertical(SPointInt start, SPointInt end)
{
    std::vector<SPointInt> points;

    if (start.y > end.y)
    {
        std::swap(start, end);
    }

    int dx = end.x - start.x;
    int dy = end.y - start.y;

    const int dir = dx < 0 ? -1 : 1;
    dx *= dir;

    int x = start.x;
    int p = 2 * dx - dy;

    for (int i = 0; i <= dy; ++i)
    {
        points.emplace_back(x, start.y + i);
        if (p >= 0)
        {
            x += dir;
            p = p - 2 * dy;
        }
        p = p + 2 * dx;
    }

    return points;
}

std::vector<SPointInt> Line(SPointInt start, SPointInt end)
{
    if (std::abs(end.x - start.x) > std::abs(end.y - start.y))
    {
        return LineHorizontal(start, end);
    }
    return LineVertical(start, end);
}
}
