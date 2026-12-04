#include "pixelbuffer.h"
#include "stroke_action.h"

CStrokeAction::CStrokeAction(CPixelBuffer& buffer, std::vector<SPixelInfo> info)
    : pixel_buffer(buffer)
    , pixel_infos(std::move(info))
{
}

void CStrokeAction::Execute()
{
    for (const auto& p : pixel_infos)
    {
        pixel_buffer.SetPixel(p.x, p.y, p.new_color);
    }
}

void CStrokeAction::Undo()
{
    for (const auto& p : pixel_infos)
    {
        pixel_buffer.SetPixel(p.x, p.y, p.old_color);
    }
}
