#ifndef TOOL_H
#define TOOL_H

#include "../math/color.h"
#include "../math/point.h"
#include <cstdint>
#include <optional>

struct SToolSettings
{
    SColor stroke_color = SColor::black;
    uint32_t brush_size = 16;
};

class ITool
{
public:
    virtual ~ITool() = default;

    virtual void OnPress(const std::optional<SPointInt>& pixel) = 0;
    virtual void OnMove(const std::optional<SPointInt>& pixel) = 0;
    virtual void OnRelease() = 0;
};

#endif // TOOL_H
