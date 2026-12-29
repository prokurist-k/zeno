#include "io/image_io.h"
#include "math/color.h"
#include "pixelbuffer.h"
#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>
#include <memory>

class ImageIOTest : public testing::Test
{
protected:
    void SetUp() override
    {
        test_dir = std::filesystem::temp_directory_path() / "zeno_image_io_tests";
        std::filesystem::create_directories(test_dir);
    }

    void TearDown() override
    {
        std::error_code ec;
        std::filesystem::remove_all(test_dir, ec);
    }

    CPixelBuffer buffer { 4, 4 };
    std::filesystem::path test_dir;
};

TEST_F(ImageIOTest, SaveAndLoadPngRoundtrip)
{
    const std::filesystem::path image = test_dir / "zeno_test.png";
    std::array<SColor, 8> colors = { SColor::black, SColor::blue, SColor::cyan, SColor::green, SColor::magenta, SColor::orange, SColor::purple, SColor::red };
    std::array<uint8_t, 3> alpha_values = { 255, 128, 0 };

    for (size_t x = 0; x < 4; ++x)
    {
        for (size_t y = 0; y < 4; ++y)
        {
            const size_t i = y * 4 + x;
            SColor color = colors[i % colors.size()];
            color.a = alpha_values[i % alpha_values.size()];
            buffer.SetPixel(x, y, color);
        }
    }

    ASSERT_TRUE(ImageIO::SavePng(image, buffer));

    std::unique_ptr<CPixelBuffer> loaded = ImageIO::LoadImage(image);

    ASSERT_NE(loaded, nullptr);
    EXPECT_EQ(loaded->GetWidth(), buffer.GetWidth());
    EXPECT_EQ(loaded->GetHeight(), buffer.GetHeight());

    for (size_t x = 0; x < 4; ++x)
    {
        for (size_t y = 0; y < 4; ++y)
        {
            EXPECT_EQ(loaded->GetPixel(x, y), buffer.GetPixel(x, y));
        }
    }
}

TEST_F(ImageIOTest, LoadNonExistentFileReturnsNullptr)
{
    const std::unique_ptr<CPixelBuffer> image = ImageIO::LoadImage(test_dir / "not_existig.png");
    EXPECT_EQ(image, nullptr);
}

TEST_F(ImageIOTest, LoadInvalidFileReturnsNullptr)
{
    const std::filesystem::path invalid_image = test_dir / "nopng.txt";
    std::ofstream ofs(invalid_image, std::ofstream::out);
    ofs << "lorem ipsum";
    ofs.close();

    const std::unique_ptr<CPixelBuffer> image = ImageIO::LoadImage(invalid_image);
    EXPECT_EQ(image, nullptr);

    std::error_code ec;
    std::filesystem::remove(invalid_image, ec);
}

TEST_F(ImageIOTest, SaveToInvalidPathReturnsFalse)
{
    const std::filesystem::path non_existing_path = test_dir / "NOTEXISTINGDIRECTORY27182818284" / "out.png";
    const bool result = ImageIO::SavePng(non_existing_path, buffer);

    EXPECT_FALSE(result);
}
