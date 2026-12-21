#ifndef PIXELBUFFER_H
#define PIXELBUFFER_H

#include "math/color.h"
#include "math/point.h"
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

constexpr int32_t MAX_WIDTH = 4096;
constexpr int32_t MAX_HEIGHT = 4096;
static_assert(MAX_WIDTH <= INT32_MAX && MAX_HEIGHT <= INT32_MAX, "Dimensions must fit into int32_t");

class CPixelBuffer
{
public:
    CPixelBuffer(const int32_t in_width, const int32_t in_height);

    int32_t GetWidth() const
    {
        return width;
    }

    int32_t GetHeight() const
    {
        return height;
    }

    void SetPixel(const int32_t x, const int32_t y, const SColor& c);
    void SetPixel(const SPointInt& point, const SColor& c);
    SColor GetPixel(const int32_t x, const int32_t y) const;
    SColor GetPixel(const SPointInt& point) const;

    std::optional<SPointInt> GetCoordinates(const size_t index) const;

    std::span<SColor> GetData();
    std::span<const SColor> GetData() const;

    bool InBounds(const int32_t x, const int32_t y) const;

private:
    size_t GetIndex(const int32_t x, const int32_t y) const;

private:
    int32_t width;
    int32_t height;

    std::vector<SColor> data;
};

#endif // PIXELBUFFER_H
