#ifndef PENCIL_TOOL_H
#define PENCIL_TOOL_H

#include "../math/color.h"
#include "../math/point.h"
#include "tool.h"

class CPencilTool : public ITool
{
public:
    CPencilTool(SToolContext& tool_context);

    virtual void OnPress(const std::optional<SPoint>& pixel) override;
    virtual void OnMove(const std::optional<SPoint>& pixel) override;
    virtual void OnRelease() override;

private:
    void PaintPixel(const SPoint& pixel, const SColor& color);

private:
    SToolContext& context;

    std::optional<SPoint> last_pixel;
};

#endif // PENCIL_TOOL_H
