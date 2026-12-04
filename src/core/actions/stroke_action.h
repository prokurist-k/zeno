#ifndef STROKE_ACTION_H
#define STROKE_ACTION_H

#include "../pixelbuffer.h"
#include "action.h"
#include <cstdint>
#include <vector>

struct SPixelInfo
{
    SColor old_color;
    SColor new_color;
    uint32_t x = 0;
    uint32_t y = 0;
};

class CStrokeAction : public IEditAction
{
public:
    CStrokeAction(CPixelBuffer& buffer, std::vector<SPixelInfo> info);

    virtual void Execute() override;
    virtual void Undo() override;

private:
    CPixelBuffer& pixel_buffer;
    std::vector<SPixelInfo> pixel_infos;
};

#endif // STROKE_ACTION_H
