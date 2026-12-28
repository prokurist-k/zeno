#include "documents/document.h"
#include "math/color.h"
#include "math/point.h"
#include "tools/eraser_tool.h"
#include "tools/tool.h"
#include <gtest/gtest.h>
#include <vector>

class EraserToolTest : public testing::Test
{
protected:
    virtual void SetUp() override
    {
        for (int32_t x = 0; x < 8; ++x)
        {
            for (int32_t y = 0; y < 8; ++y)
            {
                document.GetPixelBuffer().SetPixel(SPointInt(x, y), SColor::purple);
            }
        }

        tool_settings.eraser_size = 1;
        tool_settings.pencil_size = 1;
        tool_settings.pencile_shape = EPencilShape::square;
    }

    CDocument document { 8, 8 };
    SToolSettings tool_settings;

    CEraserTool eraser_tool { tool_settings };
};

TEST_F(EraserToolTest, SingleClick)
{
    eraser_tool.OnPress(document, SPointInt(3, 3));
    eraser_tool.OnRelease(document);

    const SColor pixel = document.GetPixelBuffer().GetPixel(3, 3);
    EXPECT_EQ(pixel, SColor::transparent);
    const SColor adjacent_pixel = document.GetPixelBuffer().GetPixel(3, 4);
    EXPECT_EQ(adjacent_pixel, SColor::purple);

    EXPECT_TRUE(document.CanUndo());
}

TEST_F(EraserToolTest, CircleShape)
{
    tool_settings.pencile_shape = EPencilShape::circle;
    tool_settings.eraser_size = 3;

    eraser_tool.OnPress(document, SPointInt(3, 3));
    eraser_tool.OnRelease(document);

    std::vector<SPointInt> expected_pixels = { SPointInt(3, 3), SPointInt(3, 2), SPointInt(3, 4), SPointInt(2, 3), SPointInt(4, 3) };

    for (const auto& p : expected_pixels)
    {
        const SColor pixel = document.GetPixelBuffer().GetPixel(p.x, p.y);
        EXPECT_EQ(pixel, SColor::transparent);
    }

    std::vector<SPointInt> adjacent_pixels = { SPointInt(2, 2), SPointInt(4, 2), SPointInt(2, 4), SPointInt(4, 4) };
    for (const auto& p : adjacent_pixels)
    {
        const SColor pixel = document.GetPixelBuffer().GetPixel(p.x, p.y);
        EXPECT_EQ(pixel, SColor::purple);
    }
}

TEST_F(EraserToolTest, SingleClickTwice)
{
    eraser_tool.OnPress(document, SPointInt(3, 3));
    eraser_tool.OnRelease(document);

    const SColor pixel = document.GetPixelBuffer().GetPixel(3, 3);
    EXPECT_EQ(pixel, SColor::transparent);

    EXPECT_TRUE(document.CanUndo());

    eraser_tool.OnPress(document, SPointInt(3, 3));
    eraser_tool.OnRelease(document);

    document.Undo();

    EXPECT_FALSE(document.CanUndo());
}

TEST_F(EraserToolTest, CancelErase)
{
    eraser_tool.OnPress(document, SPointInt(3, 3));
    eraser_tool.Cancel(document);

    SColor pixel = document.GetPixelBuffer().GetPixel(3, 3);
    EXPECT_EQ(pixel, SColor::purple);
}

TEST_F(EraserToolTest, UndoRedoErase)
{
    eraser_tool.OnPress(document, SPointInt(3, 3));
    eraser_tool.OnRelease(document);

    SColor pixel = document.GetPixelBuffer().GetPixel(3, 3);
    EXPECT_EQ(pixel, SColor::transparent);

    document.Undo();

    pixel = document.GetPixelBuffer().GetPixel(3, 3);
    EXPECT_EQ(pixel, SColor::purple);

    document.Redo();

    pixel = document.GetPixelBuffer().GetPixel(3, 3);
    EXPECT_EQ(pixel, SColor::transparent);
}
