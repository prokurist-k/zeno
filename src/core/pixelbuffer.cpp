#include "math/color.h"
#include "pixelbuffer.h"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string>

CPixelBuffer::CPixelBuffer(const int32_t in_width, const int32_t in_height)
    : width(in_width)
    , height(in_height)
{
    if (!(width > 0 && width <= MAX_WIDTH && height > 0 && height <= MAX_HEIGHT))
    {
        throw std::invalid_argument("CPixelBuffer: invalid size " + std::to_string(width) + "x" + std::to_string(height) + ". Allowed: 1.." + std::to_string(MAX_WIDTH) + " x 1.." + std::to_string(MAX_HEIGHT) + ".");
    }

    size_t n = static_cast<size_t>(width) * static_cast<size_t>(height);
    data.resize(n, SColor::transparent);
}

void CPixelBuffer::SetPixel(const int32_t x, const int32_t y, const SColor& c)
{
    if (!InBounds(x, y))
    {
        return;
    }

    const size_t index = GetIndex(x, y);
    data[index] = c;
}

void CPixelBuffer::SetPixel(const SPointInt& point, const SColor& c)
{
    SetPixel(point.x, point.y, c);
}

SColor CPixelBuffer::GetPixel(const int32_t x, const int32_t y) const
{
    assert(InBounds(x, y) && "GetPixel: coordinates out of bounds. Check with InBounds() first.");
    return data[GetIndex(x, y)];
}

SColor CPixelBuffer::GetPixel(const SPointInt& point) const
{
    return GetPixel(point.x, point.y);
}

std::optional<SPointInt> CPixelBuffer::GetCoordinates(const size_t index) const
{
    if (index >= data.size())
    {
        return std::nullopt;
    }

    const size_t y = index / static_cast<size_t>(width);
    const size_t x = index % static_cast<size_t>(width);

    return SPointInt(static_cast<int32_t>(x), static_cast<int32_t>(y));
}

std::span<SColor> CPixelBuffer::GetData()
{
    return std::span<SColor>(data.data(), data.size());
}

std::span<const SColor> CPixelBuffer::GetData() const
{
    return std::span<const SColor>(data.data(), data.size());
}

std::size_t CPixelBuffer::GetIndex(const int32_t x, const int32_t y) const
{
    assert(InBounds(x, y) && "GetIndex: precondition violated. Caller did not check InBounds().");
    return static_cast<size_t>(x) + static_cast<size_t>(y) * static_cast<size_t>(width);
}

bool CPixelBuffer::InBounds(const int32_t x, const int32_t y) const
{
    return x >= 0 && x < width && y >= 0 && y < height;
}
