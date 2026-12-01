#include "math/color.h"
#include <gtest/gtest.h>

class ColorTest : public testing::Test
{
public:
    struct ColorPair
    {
        SColor a;
        SColor b;
    };

protected:
    ColorPair equal_colors[6] = {
        { SColor(255, 184, 14, 164), SColor(255, 184, 14, 164) },
        { SColor(134, 54, 78, 255), SColor(134, 54, 78, 255) },
        { SColor(55, 47, 2, 15), SColor(55, 47, 2, 15) },
        { SColor(1, 1, 1, 1), SColor(1, 1, 1, 1) },
        { SColor::transparent, SColor::transparent },
        { SColor::yellow, SColor::yellow },
    };

    ColorPair unequal_colors[6] = {
        { SColor(255, 184, 14, 164), SColor(254, 184, 14, 164) },
        { SColor(134, 54, 78, 255), SColor(134, 53, 78, 255) },
        { SColor(55, 47, 2, 15), SColor(55, 47, 3, 15) },
        { SColor(1, 1, 1, 1), SColor(1, 1, 1, 0) },
        { SColor::transparent, SColor::black },
        { SColor::black, SColor::white },
    };
};

TEST_F(ColorTest, EqualColorsAreEqual)
{
    for (const auto& c : equal_colors)
    {
        SCOPED_TRACE(testing::Message() << "a=" << c.a << " b=" << c.b);

        EXPECT_EQ(c.a, c.b);
        EXPECT_FALSE(c.a != c.b);
    }
}

TEST_F(ColorTest, UnequalColorsAreNotEqual)
{
    for (const auto& c : unequal_colors)
    {
        SCOPED_TRACE(testing::Message() << "a=" << c.a << " b=" << c.b);

        EXPECT_NE(c.a, c.b);
        EXPECT_FALSE(c.a == c.b);
    }
}

TEST_F(ColorTest, DefaultConstructedIsOpaqueBlack)
{
    SColor c;
    EXPECT_EQ(c, SColor(0, 0, 0, 255));
}

TEST_F(ColorTest, AlphaDefaultsToOpaque)
{
    SColor c(1, 2, 3);
    EXPECT_EQ(static_cast<int>(c.a), 255);
}
