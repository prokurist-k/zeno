#include "../core/pixelbuffer.h"
#include "math/color.h"
#include <cstddef>
#include <cstdint>
#include <gtest/gtest.h>

class PixelBufferTest : public testing::Test
{
public:
    struct PixelCase
    {
        int32_t x, y;
        size_t expected_index;
        SColor color;
    };

protected:
    static constexpr int32_t default_width = 4;
    static constexpr int32_t default_height = 3;
    static constexpr size_t default_pixel_count = default_width * default_height;

    PixelCase buffer_infos[4] = { { 0, 0, 0, SColor::black }, { 3, 0, 3, SColor::blue }, { 0, 1, 4, SColor::green }, { 3, 2, 11, SColor::magenta } };
    SPointInt invalid_points[6] = { { 0, -1 }, { -1, 0 }, { 4, 0 }, { 0, 3 }, { 4, 3 }, { -1, -1 } };
};

TEST_F(PixelBufferTest, ConstructorWithValidDimensions)
{
    CPixelBuffer buffer(1024, 512);

    EXPECT_EQ(buffer.GetWidth(), 1024);
    EXPECT_EQ(buffer.GetHeight(), 512);
}

TEST_F(PixelBufferTest, ConstructorInitializesPixels)
{
    CPixelBuffer buffer(default_width, default_height);
    ASSERT_EQ(buffer.GetData().size(), default_pixel_count);

    for (const SColor& color : buffer.GetData())
    {
        EXPECT_EQ(color, SColor::transparent);
    }
}

TEST_F(PixelBufferTest, ConstructorThrowsForInvalidDimensions)
{
    EXPECT_THROW(CPixelBuffer(0, 5), std::invalid_argument);
    EXPECT_THROW(CPixelBuffer(6, 0), std::invalid_argument);
    EXPECT_THROW(CPixelBuffer(-512, 100), std::invalid_argument);
    EXPECT_THROW(CPixelBuffer(MAX_WIDTH + 1, 1), std::invalid_argument);
    EXPECT_THROW(CPixelBuffer(1, MAX_HEIGHT + 1), std::invalid_argument);
}

TEST_F(PixelBufferTest, SetPixelStoresColorAtExpectedIndex)
{
    for (const auto& info : buffer_infos)
    {
        SCOPED_TRACE(testing::Message() << "x=" << info.x << " y=" << info.y);

        CPixelBuffer buffer(default_width, default_height);
        buffer.SetPixel(info.x, info.y, info.color);
        EXPECT_EQ(buffer.GetData()[info.expected_index], info.color);
    }
}

TEST_F(PixelBufferTest, SetPixelChangesOnlyTargetPixel)
{
    for (const auto& info : buffer_infos)
    {
        SCOPED_TRACE(testing::Message() << "x=" << info.x << " y=" << info.y);

        CPixelBuffer buffer(default_width, default_height);
        buffer.SetPixel(info.x, info.y, info.color);
        ASSERT_EQ(buffer.GetData().size(), default_pixel_count);

        for (size_t i = 0; i < default_pixel_count; ++i)
        {
            if (i == info.expected_index)
            {
                EXPECT_EQ(buffer.GetData()[i], info.color);
            }
            else
            {
                EXPECT_EQ(buffer.GetData()[i], SColor::transparent);
            }
        }
    }
}

TEST_F(PixelBufferTest, SetPixelNotInBounds)
{
    for (const auto& p : invalid_points)
    {
        SCOPED_TRACE(testing::Message() << "x=" << p.x << " y=" << p.y);
        CPixelBuffer buffer(default_width, default_height);
        buffer.SetPixel(p.x, p.y, SColor::red);
        ASSERT_EQ(buffer.GetData().size(), default_pixel_count);

        for (size_t i = 0; i < default_pixel_count; ++i)
        {
            EXPECT_EQ(buffer.GetData()[i], SColor::transparent);
        }
    }
}
