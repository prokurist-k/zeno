#ifndef TOOL_H
#define TOOL_H

#include "../math/color.h"
#include "../math/point.h"
#include <cstdint>
#include <optional>

enum class EPencilShape
{
    square,
    circle
};

struct SToolSettings
{
    SColor stroke_color = SColor::black;
    SColor eraser_color = SColor::transparent;
    uint32_t pencil_size = 16;
    uint32_t eraser_size = 16;
    EPencilShape pencile_shape = EPencilShape::square;
};

class ITool
{
public:
    virtual ~ITool() = default;

    virtual void OnPress(const std::optional<SPointInt>& pixel) = 0;
    virtual void OnMove(const std::optional<SPointInt>& pixel) = 0;
    virtual void OnRelease() = 0;
    virtual void Cancel() = 0;
};

#endif // TOOL_H
