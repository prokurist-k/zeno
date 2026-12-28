#include "documents/document.h"
#include "math/color.h"
#include "math/point.h"
#include "tools/pencil_tool.h"
#include "tools/tool.h"
#include <gtest/gtest.h>
#include <vector>

class PencilToolTest : public testing::Test
{
protected:
    virtual void SetUp() override
    {
        tool_settings.pencil_size = 1;
        tool_settings.pencile_shape = EPencilShape::square;
        tool_settings.stroke_color = SColor::purple;
    }

    CDocument document { 8, 8 };
    SToolSettings tool_settings;

    CPencilTool pencil_tool { tool_settings };
};

TEST_F(PencilToolTest, SingleClick)
{
    pencil_tool.OnPress(document, SPointInt(3, 3));
    pencil_tool.OnRelease(document);

    const SColor pixel = document.GetPixelBuffer().GetPixel(3, 3);
    EXPECT_EQ(pixel, SColor::purple);
    const SColor adjacent_pixel = document.GetPixelBuffer().GetPixel(3, 4);
    EXPECT_EQ(adjacent_pixel, SColor::transparent);

    EXPECT_TRUE(document.CanUndo());
}

TEST_F(PencilToolTest, LineInterpolation)
{
    pencil_tool.OnPress(document, SPointInt(1, 1));
    pencil_tool.OnMove(document, SPointInt(4, 1));
    pencil_tool.OnRelease(document);

    for (int32_t x = 1; x <= 4; ++x)
    {
        const SColor pixel = document.GetPixelBuffer().GetPixel(x, 1);
        EXPECT_EQ(pixel, SColor::purple);

        const SColor adjacent_pixel = document.GetPixelBuffer().GetPixel(x, 2);
        EXPECT_EQ(adjacent_pixel, SColor::transparent);

        EXPECT_TRUE(document.CanUndo());
    }
}

TEST_F(PencilToolTest, BrushSizeSquare)
{
    tool_settings.pencil_size = 3;

    SPointInt target = SPointInt(3, 3);
    const int32_t offset = tool_settings.pencil_size / 2;
    pencil_tool.OnPress(document, target);
    pencil_tool.OnRelease(document);

    for (int32_t dy = 0; dy < tool_settings.pencil_size; ++dy)
    {
        for (int32_t dx = 0; dx < tool_settings.pencil_size; ++dx)
        {

            uint32_t x = target.x - offset + dx;
            uint32_t y = target.y - offset + dy;
            const SColor pixel = document.GetPixelBuffer().GetPixel(x, y);
            EXPECT_EQ(pixel, SColor::purple);
        }
    }
}

TEST_F(PencilToolTest, BrushSizeCircle)
{
    tool_settings.pencile_shape = EPencilShape::circle;
    tool_settings.pencil_size = 3;

    SPointInt target = SPointInt(3, 3);

    pencil_tool.OnPress(document, target);
    pencil_tool.OnRelease(document);

    std::vector<SPointInt> expected_pixels = { SPointInt(3, 3), SPointInt(3, 2), SPointInt(3, 4), SPointInt(2, 3), SPointInt(4, 3) };

    for (const auto& p : expected_pixels)
    {
        const SColor pixel = document.GetPixelBuffer().GetPixel(p.x, p.y);
        EXPECT_EQ(pixel, SColor::purple);
    }

    std::vector<SPointInt> transparent_pixels = { SPointInt(2, 2), SPointInt(4, 2), SPointInt(2, 4), SPointInt(4, 4) };
    for (const auto& p : transparent_pixels)
    {
        const SColor pixel = document.GetPixelBuffer().GetPixel(p.x, p.y);
        EXPECT_EQ(pixel, SColor::transparent);
    }
}

TEST_F(PencilToolTest, OnPressWithNoValueAndPaintOnEdge)
{
    pencil_tool.OnPress(document, std::nullopt);
    pencil_tool.OnRelease(document);

    EXPECT_FALSE(document.CanUndo());

    tool_settings.pencil_size = 3;
    pencil_tool.OnPress(document, SPointInt(0, 0));

    std::vector<SPointInt> pixels = { SPointInt(0, 0), SPointInt(1, 0), SPointInt(0, 1), SPointInt(1, 1) };
    for (const auto& p : pixels)
    {
        SColor color = document.GetPixelBuffer().GetPixel(p);
        EXPECT_EQ(color, SColor::purple);
    }
}

TEST_F(PencilToolTest, SameColor)
{
    pencil_tool.OnPress(document, SPointInt(2, 2));
    pencil_tool.OnRelease(document);

    pencil_tool.OnPress(document, SPointInt(2, 2));
    pencil_tool.OnRelease(document);

    document.Undo();
    EXPECT_FALSE(document.CanUndo());
}

TEST_F(PencilToolTest, CancelStroke)
{
    pencil_tool.OnPress(document, SPointInt(1, 1));
    pencil_tool.OnMove(document, SPointInt(7, 7));
    pencil_tool.Cancel(document);

    for (int32_t x = 1; x <= 7; ++x)
    {
        for (int32_t y = 1; y <= 7; ++y)
        {
            const SColor pixel = document.GetPixelBuffer().GetPixel(x, y);
            EXPECT_EQ(pixel, SColor::transparent);
        }
    }
    EXPECT_FALSE(document.CanUndo());
}

TEST_F(PencilToolTest, UndoRedo)
{
    pencil_tool.OnPress(document, SPointInt(1, 1));
    pencil_tool.OnRelease(document);

    SColor pixel = document.GetPixelBufferConst().GetPixel(SPointInt(1, 1));
    EXPECT_EQ(pixel, SColor::purple);

    document.Undo();
    pixel = document.GetPixelBufferConst().GetPixel(SPointInt(1, 1));
    EXPECT_EQ(pixel, SColor::transparent);

    document.Redo();
    pixel = document.GetPixelBufferConst().GetPixel(SPointInt(1, 1));
    EXPECT_EQ(pixel, SColor::purple);
}
