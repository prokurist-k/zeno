#ifndef COLOR_H
#define COLOR_H

#include <cstdint>
#include <ostream>

struct SColor
{
    static const SColor white;
    static const SColor black;
    static const SColor transparent;
    static const SColor red;
    static const SColor green;
    static const SColor blue;
    static const SColor yellow;
    static const SColor cyan;
    static const SColor magenta;
    static const SColor orange;
    static const SColor purple;

    constexpr SColor()
        : r(0)
        , g(0)
        , b(0)
        , a(255)
    {
    }

    constexpr SColor(uint8_t in_r, uint8_t in_g, uint8_t in_b, uint8_t in_a = 255)
        : r(in_r)
        , g(in_g)
        , b(in_b)
        , a(in_a)
    {
    }

    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;

    friend std::ostream& operator<<(std::ostream& os, const SColor& c)
    {
        os << "(" << static_cast<int>(c.r) << ", " << static_cast<int>(c.g) << ", " << static_cast<int>(c.b) << ", " << static_cast<int>(c.a) << ")";
        return os;
    }

    bool operator==(const SColor& other) const
    {
        return r == other.r && g == other.g && b == other.b && a == other.a;
    }

    bool operator!=(const SColor& other) const
    {
        return !(*this == other);
    }
};

static_assert(sizeof(SColor) == 4, "SColor must be exaclty 4 bytes (RGBA8888 layout)");

#endif // COLOR_H
