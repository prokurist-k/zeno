#ifndef TOOL_H
#define TOOL_H

#include "../math/point.h"
#include <optional>

class ITool
{
public:
    virtual ~ITool() = default;

    virtual void OnPress(const std::optional<SPoint>& pixel) = 0;
    virtual void OnMove(const std::optional<SPoint>& pixel) = 0;
    virtual void OnRelease() = 0;
};

#endif // TOOL_H
