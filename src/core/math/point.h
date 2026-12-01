#ifndef POINT_H
#define POINT_H

#include <cstdint>
#include <ostream>
struct SPoint
{
    SPoint()
        : x(0)
        , y(0)
    {
    }

    SPoint(int32_t in_value)
        : x(in_value)
        , y(in_value)
    {
    }

    SPoint(int32_t in_x, int32_t in_y)
        : x(in_x)
        , y(in_y)
    {
    }

    friend std::ostream& operator<<(std::ostream& os, const SPoint& p)
    {
        os << "(" << static_cast<int>(p.x) << ", " << static_cast<int>(p.y) << ")";
        return os;
    }

    bool operator==(const SPoint& other) const;
    bool operator!=(const SPoint& other) const;

    SPoint operator+(const SPoint& other) const;
    SPoint operator-(const SPoint& other) const;

    int32_t x;
    int32_t y;
};

#endif // POINT_H
