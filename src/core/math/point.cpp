#include "point.h"

bool SPoint::operator==(const SPoint& other) const
{
    return x == other.x && y == other.y;
}
bool SPoint::operator!=(const SPoint& other) const
{
    return !(*this == other);
}

SPoint SPoint::operator+(const SPoint& other) const
{
    return SPoint(x + other.x, y + other.y);
}

SPoint SPoint::operator-(const SPoint& other) const
{
    return SPoint(x - other.x, y - other.y);
}
