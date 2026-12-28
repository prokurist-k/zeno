#include "../documents/document.h"
#include "actions/stroke_action.h"
#include "math/color.h"
#include "math/line.h"
#include "math/point.h"
#include "pencil_tool.h"
#include "pixelbuffer.h"
#include "tools/tool.h"
#include <cstdint>
#include <memory>
#include <optional>
#include <vector>

CPencilTool::CPencilTool(const SToolSettings& settings)
    : tool_settings(settings)
{
}

void CPencilTool::OnPress(CDocument& document, const std::optional<SPointInt>& pixel)
{
    pixel_map.clear();

    last_pixel = pixel;
    if (pixel.has_value())
    {
        PaintPixel(document, *pixel, tool_settings.stroke_color);
    }
}

void CPencilTool::OnMove(CDocument& document, const std::optional<SPointInt>& pixel)
{
    if (pixel.has_value() && last_pixel.has_value())
    {
        std::vector<SPointInt> pixels = Raster::Line(*last_pixel, *pixel);
        for (const SPointInt& p : pixels)
        {
            PaintPixel(document, p, tool_settings.stroke_color);
        }
    }
    else if (pixel.has_value())
    {
        PaintPixel(document, *pixel, tool_settings.stroke_color);
    }
    last_pixel = pixel;
}

void CPencilTool::OnRelease(CDocument& document)
{
    if (!pixel_map.empty())
    {
        CPixelBuffer& pixel_buffer = document.GetPixelBuffer();
        std::vector<SPixelInfo> pixel_infos;
        pixel_infos.reserve(pixel_map.size());
        for (const auto& [key, pixel_info] : pixel_map)
        {
            std::optional<SPointInt> point = pixel_buffer.GetCoordinates(key);
            assert(point.has_value());
            pixel_infos.emplace_back(pixel_info.old_color, pixel_info.new_color, point->x, point->y);
        }
        document.PushAction(std::make_unique<CStrokeAction>(pixel_buffer, std::move(pixel_infos)));
    }
    pixel_map.clear();
    last_pixel.reset();
}

void CPencilTool::Cancel(CDocument& document)
{
    CPixelBuffer& pixel_buffer = document.GetPixelBuffer();
    const int32_t width = pixel_buffer.GetWidth();
    for (const auto& [key, pixel_info] : pixel_map)
    {
        const uint32_t x = key % width;
        const uint32_t y = key / width;

        pixel_buffer.SetPixel(SPointInt(x, y), pixel_info.old_color);
    }
    pixel_map.clear();
    last_pixel.reset();
}

void CPencilTool::PaintPixel(CDocument& document, const SPointInt& center, const SColor& color)
{
    const int32_t size = static_cast<int32_t>(tool_settings.pencil_size);
    const int32_t offset = size / 2;

    const double circle_center = (size - 1) * 0.5;
    const double radius = size * 0.5 - 0.2;
    const double radius_sq = radius * radius;

    for (int32_t dy = 0; dy < size; ++dy)
    {
        for (int32_t dx = 0; dx < size; ++dx)
        {
            if (tool_settings.pencile_shape == EPencilShape::circle)
            {
                const double dist_x = dx - circle_center;
                const double dist_y = dy - circle_center;
                if (dist_x * dist_x + dist_y * dist_y > radius_sq)
                {
                    continue;
                }
            }

            uint32_t x = center.x - offset + dx;
            uint32_t y = center.y - offset + dy;
            PaintSinglePixel(document, SPointInt(x, y), color);
        }
    }
}

void CPencilTool::PaintSinglePixel(CDocument& document, const SPointInt& pixel, const SColor& color)
{
    CPixelBuffer& pixel_buffer = document.GetPixelBuffer();
    if (!pixel_buffer.InBounds(pixel.x, pixel.y))
    {
        return;
    }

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
