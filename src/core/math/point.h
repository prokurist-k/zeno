#ifndef POINT_H
#define POINT_H

#include <cstdint>
#include <ostream>

template <typename T>
concept PointType = std::is_arithmetic_v<T>;

template <PointType Type>
struct TPoint
{
    friend std::ostream& operator<<(std::ostream& os, const TPoint& p)
    {
        os << "(" << p.x << ", " << p.y << ")";
        return os;
    }

    bool operator==(const TPoint& other) const
    {
        return x == other.x && y == other.y;
    }

    bool operator!=(const TPoint& other) const
    {
        return !(*this == other);
    }

    TPoint operator+(const TPoint& other) const
    {
        return TPoint(x + other.x, y + other.y);
    }

    TPoint operator-(const TPoint& other) const
    {
        return TPoint(x - other.x, y - other.y);
    }

    Type x {};
    Type y {};
};

using SPointInt = TPoint<int32_t>;
using SPointFloat = TPoint<double>;

// struct SPoint
// {
//     SPoint()
//         : x(0)
//         , y(0)
//     {
//     }
//
//     SPoint(int32_t in_value)
//         : x(in_value)
//         , y(in_value)
//     {
//     }
//
//     SPoint(int32_t in_x, int32_t in_y)
//         : x(in_x)
//         , y(in_y)
//     {
//     }
//
//     friend std::ostream& operator<<(std::ostream& os, const SPoint& p)
//     {
//         os << "(" << static_cast<int>(p.x) << ", " << static_cast<int>(p.y) << ")";
//         return os;
//     }
//
//     bool operator==(const SPoint& other) const;
//     bool operator!=(const SPoint& other) const;
//
//     SPoint operator+(const SPoint& other) const;
//     SPoint operator-(const SPoint& other) const;
//
//     int32_t x;
//     int32_t y;
// };
//
// struct SPointF
// {
//     SPointF()
//         : x(0.0)
//         , y(0.0)
//     {
//     }
//
//     SPointF(double in_value)
//         : x(in_value)
//         , y(in_value)
//     {
//     }
//
//     SPointF(double in_x, double in_y)
//         : x(in_x)
//         , y(in_y)
//     {
//     }
//
//     bool operator==(const SPointF& other) const;
//     bool operator!=(const SPointF& other) const;
//
//     SPointF operator+(const SPointF& other) const;
//     SPointF operator-(const SPointF& other) const;
//
//     double x = 0.0;
//     double y = 0.0;
// };

#endif // POINT_H
