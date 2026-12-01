#include "math/line.h"
#include "pencil_tool.h"

CPencilTool::CPencilTool(SToolContext& tool_context)
    : context(tool_context)
{
}

void CPencilTool::OnPress(const std::optional<SPoint>& pixel)
{
    last_pixel = pixel;
    if (pixel.has_value())
    {
        PaintPixel(*pixel, SColor::red);
    }
}

void CPencilTool::OnMove(const std::optional<SPoint>& pixel)
{
    if (pixel.has_value() && last_pixel.has_value())
    {
        std::vector<SPoint> pixels = Raster::Line(*last_pixel, *pixel);
        for (const SPoint& p : pixels)
        {
            PaintPixel(p, SColor::red);
        }
    }
    else if (pixel.has_value())
    {
        PaintPixel(*pixel, SColor::red);
    }
    last_pixel = pixel;
}

void CPencilTool::OnRelease()
{
    last_pixel.reset();
}

void CPencilTool::PaintPixel(const SPoint& pixel, const SColor& color)
{
    context.buffer.SetPixel(pixel.x, pixel.y, color);
}
