#ifndef TOOL_H
#define TOOL_H

#include "../documents/document.h"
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

    virtual void OnPress(CDocument& document, const std::optional<SPointInt>& pixel) = 0;
    virtual void OnMove(CDocument& document, const std::optional<SPointInt>& pixel) = 0;
    virtual void OnRelease(CDocument& document) = 0;
    virtual void Cancel(CDocument& document) = 0;
};

#endif // TOOL_H
