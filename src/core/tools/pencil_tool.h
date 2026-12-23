#ifndef PENCIL_TOOL_H
#define PENCIL_TOOL_H

#include "../actions/stroke_action.h"
#include "../documents/document.h"
#include "../math/color.h"
#include "../math/point.h"
#include "tool.h"
#include <cstdint>
#include <map>

class CPencilTool : public ITool
{
public:
    CPencilTool(const SToolSettings& settings);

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

#endif // PENCIL_TOOL_H
