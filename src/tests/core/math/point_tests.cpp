#include "math/point.h"
#include <gtest/gtest.h>

template <typename T>
class PointTest : public testing::Test
{
};

using TestedPointTypes = ::testing::Types<int32_t, int64_t, float, double>;
TYPED_TEST_SUITE(PointTest, TestedPointTypes);

TYPED_TEST(PointTest, DefaultConstruction)
{
    const TPoint<TypeParam> p;
    EXPECT_EQ(p.x, TypeParam { 0 });
    EXPECT_EQ(p.y, TypeParam { 0 });
}

TYPED_TEST(PointTest, EqualWorksForAllTypes)
{
    const TPoint<TypeParam> a { TypeParam { 2 }, TypeParam { 2 } };
    const TPoint<TypeParam> b { TypeParam { 2 }, TypeParam { 2 } };

    EXPECT_EQ(a, b);
}

TYPED_TEST(PointTest, UnequalWorksForAllTypes)
{
    const TPoint<TypeParam> a { TypeParam { 3 }, TypeParam { 1 } };
    const TPoint<TypeParam> b { TypeParam { 2 }, TypeParam { 4 } };

    EXPECT_NE(a, b);
}

TYPED_TEST(PointTest, AdditionWorksForAllTypes)
{
    const TPoint<TypeParam> a { TypeParam { 1 }, TypeParam { 2 } };
    const TPoint<TypeParam> b { TypeParam { 3 }, TypeParam { 5 } };
    const TPoint<TypeParam> expected { TypeParam { 4 }, TypeParam { 7 } };

    EXPECT_EQ(a + b, expected);
}

TYPED_TEST(PointTest, SubtractionWorksForAllTypes)
{
    const TPoint<TypeParam> a { TypeParam { 1 }, TypeParam { 2 } };
    const TPoint<TypeParam> b { TypeParam { 3 }, TypeParam { 5 } };
    const TPoint<TypeParam> expected { TypeParam { -2 }, TypeParam { -3 } };

    EXPECT_EQ(a - b, expected);
}
