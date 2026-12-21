#include "math/line.h"
#include "math/point.h"
#include <algorithm>
#include <gtest/gtest.h>
#include <vector>

class LineTest : public testing::Test
{
public:
    struct LinePair
    {
        SPointInt start;
        SPointInt end;
    };

protected:
    LinePair lines[20] = {
        // Short lines
        LinePair { SPointInt(3, 3), SPointInt(3, 3) },
        LinePair { SPointInt(0, 0), SPointInt(1, 0) },

        // All directions from (5, 5)
        LinePair { SPointInt(5, 5), SPointInt(10, 5) },
        LinePair { SPointInt(5, 5), SPointInt(0, 5) },
        LinePair { SPointInt(5, 5), SPointInt(5, 10) },
        LinePair { SPointInt(5, 5), SPointInt(5, 0) },
        LinePair { SPointInt(5, 5), SPointInt(10, 10) },
        LinePair { SPointInt(5, 5), SPointInt(0, 0) },
        LinePair { SPointInt(5, 5), SPointInt(10, 0) },
        LinePair { SPointInt(5, 5), SPointInt(0, 10) },

        // (|dx| > |dy|)
        LinePair { SPointInt(0, 0), SPointInt(10, 3) },
        LinePair { SPointInt(0, 10), SPointInt(10, 7) },
        LinePair { SPointInt(10, 0), SPointInt(0, 3) },
        LinePair { SPointInt(10, 10), SPointInt(0, 7) },

        // (|dy| > |dx|)
        LinePair { SPointInt(0, 0), SPointInt(3, 10) },
        LinePair { SPointInt(10, 0), SPointInt(7, 10) },
        LinePair { SPointInt(0, 10), SPointInt(3, 0) },
        LinePair { SPointInt(10, 10), SPointInt(7, 0) },

        // Uneven values
        LinePair { SPointInt(20, 2), SPointInt(2, 17) },
        LinePair { SPointInt(5, 5), SPointInt(1, 16) },
    };
};

TEST_F(LineTest, HasExpectedSizeAndEndpoints)
{
    for (const auto& line : lines)
    {
        const SPointInt start = line.start;
        const SPointInt end = line.end;

        SCOPED_TRACE(testing::Message() << "start=(" << start.x << "," << start.y << ") end=(" << end.x << "," << end.y << ")");

        const int expected_size = std::max(std::abs(end.x - start.x), std::abs(end.y - start.y)) + 1;

        std::vector<SPointInt> points = Raster::Line(start, end);
        ASSERT_FALSE(points.empty());

        EXPECT_EQ(points.size(), expected_size);
        EXPECT_TRUE((points.front() == start && points.back() == end) || (points.front() == end && points.back() == start));
    }
}

TEST_F(LineTest, HasNoGaps)
{
    for (const auto& line : lines)
    {
        const SPointInt start = line.start;
        const SPointInt end = line.end;

        SCOPED_TRACE(testing::Message() << "start=(" << start.x << "," << start.y << ") end=(" << end.x << "," << end.y << ")");

        std::vector<SPointInt> points = Raster::Line(start, end);
        ASSERT_FALSE(points.empty());

        for (int i = 1; i < points.size(); ++i)
        {
            const int step_x = std::abs(points[i].x - points[i - 1].x);
            const int step_y = std::abs(points[i].y - points[i - 1].y);

            EXPECT_LE(step_x, 1);
            EXPECT_LE(step_y, 1);
            EXPECT_GT(step_x + step_y, 0);
        }
    }
}

TEST_F(LineTest, IsSymmetric)
{
    for (const auto& line : lines)
    {
        const SPointInt start = line.start;
        const SPointInt end = line.end;

        SCOPED_TRACE(testing::Message() << "start=(" << start.x << "," << start.y << ") end=(" << end.x << "," << end.y << ")");

        std::vector<SPointInt> forward = Raster::Line(start, end);
        ASSERT_FALSE(forward.empty());
        std::vector<SPointInt> backward = Raster::Line(end, start);
        ASSERT_FALSE(backward.empty());

        EXPECT_EQ(forward.size(), backward.size());
        EXPECT_EQ(forward, backward);
    }
}
