#include "../documents/document.h"
#include "actions/stroke_action.h"
#include "math/color.h"
#include "math/line.h"
#include "pencil_tool.h"
#include "pixelbuffer.h"
#include <cstdint>
#include <memory>
#include <optional>
#include <vector>

CPencilTool::CPencilTool(CDocument& doc, const SToolSettings& settings)
    : document(doc)
    , tool_settings(settings)
{
}

void CPencilTool::OnPress(const std::optional<SPoint>& pixel)
{
    pixel_map.clear();

    last_pixel = pixel;
    if (pixel.has_value())
    {
        PaintPixel(*pixel, tool_settings.stroke_color);
    }
}

void CPencilTool::OnMove(const std::optional<SPoint>& pixel)
{
    if (pixel.has_value() && last_pixel.has_value())
    {
        std::vector<SPoint> pixels = Raster::Line(*last_pixel, *pixel);
        for (const SPoint& p : pixels)
        {
            PaintPixel(p, tool_settings.stroke_color);
        }
    }
    else if (pixel.has_value())
    {
        PaintPixel(*pixel, tool_settings.stroke_color);
    }
    last_pixel = pixel;
}

void CPencilTool::OnRelease()
{
    if (!pixel_map.empty())
    {
        CPixelBuffer& pixel_buffer = document.GetPixelBuffer();
        std::vector<SPixelInfo> pixel_infos;
        pixel_infos.reserve(pixel_map.size());
        for (const auto& [key, pixel_info] : pixel_map)
        {
            std::optional<SPoint> point = pixel_buffer.GetCoordinates(key);
            assert(point.has_value());
            pixel_infos.emplace_back(pixel_info.old_color, pixel_info.new_color, point->x, point->y);
        }
        document.PushAction(std::make_unique<CStrokeAction>(pixel_buffer, std::move(pixel_infos)));
    }
    pixel_map.clear();
    last_pixel.reset();
}

void CPencilTool::PaintPixel(const SPoint& pixel, const SColor& color)
{
    CPixelBuffer& pixel_buffer = document.GetPixelBuffer();
    const SColor old_color = pixel_buffer.GetPixel(pixel);
    if (old_color == color)
    {
        return;
    }

    const uint32_t key = pixel.y * pixel_buffer.GetWidth() + pixel.x;

    const auto [it, inserted] = pixel_map.try_emplace(key, old_color, color);
    if (!inserted)
    {
        it->second.new_color = color;
    }

    pixel_buffer.SetPixel(pixel.x, pixel.y, color);
}
