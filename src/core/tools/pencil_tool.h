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
    CPencilTool(CDocument& doc, const SToolSettings& settings);

    virtual void OnPress(const std::optional<SPointInt>& pixel) override;
    virtual void OnMove(const std::optional<SPointInt>& pixel) override;
    virtual void OnRelease() override;
    virtual void Cancel() override;

private:
    void PaintPixel(const SPointInt& center, const SColor& color);
    void PaintSinglePixel(const SPointInt& pixel, const SColor& color);

private:
    CDocument& document;
    const SToolSettings& tool_settings;
    std::optional<SPointInt> last_pixel;

    std::map<uint32_t, SPixelInfo> pixel_map;
};

#endif // PENCIL_TOOL_H
