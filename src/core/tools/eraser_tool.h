#ifndef ERASER_TOOL_H
#define ERASER_TOOL_H

#include "../actions/stroke_action.h"
#include "tool.h"
#include <map>

class CEraserTool : public ITool
{
public:
    CEraserTool(const SToolSettings& settings);

    virtual void OnPress(CDocument& document, const std::optional<SPointInt>& pixel) override;
    virtual void OnMove(CDocument& document, const std::optional<SPointInt>& pixel) override;
    virtual void OnRelease(CDocument& document) override;
    virtual void Cancel(CDocument& document) override;

private:
    void PaintPixel(CDocument& document, const SPointInt& center, const SColor& color);
    void PaintSinglePixel(CDocument& document, const SPointInt& pixel, const SColor& color);

private:
    const SToolSettings& tool_settings;
    std::optional<SPointInt> last_pixel;
    std::map<uint32_t, SPixelInfo> pixel_map;
};

#endif // ERASER_TOOL_H
