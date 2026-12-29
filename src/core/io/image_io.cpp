#include "image_io.h"
#include "logging/log.h"
#include "math/color.h"
#include "pixelbuffer.h"
#include <cstdint>
#include <memory>

#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../third_party/stb/stb_image.h"
#include "../third_party/stb/stb_image_write.h"

namespace ImageIO
{
bool SavePng(const std::filesystem::path& path, const CPixelBuffer& buffer)
{
    const int widht = static_cast<int>(buffer.GetWidth());
    const int height = static_cast<int>(buffer.GetHeight());
    int result = stbi_write_png(path.string().c_str(), widht, height, 4, buffer.GetData().data(), widht * sizeof(SColor));
    if (result == 0)
    {
        ZENO_LOG(Error, "Failed to save png at path '%s'", path.string().c_str())
        return false;
    }
    return result != 0;
}

std::unique_ptr<CPixelBuffer> LoadImage(const std::filesystem::path& path)
{
    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* data = stbi_load(path.string().c_str(), &width, &height, &channels, 4);
    if (data == nullptr || width <= 0 || height <= 0)
    {
        ZENO_LOG(Error, "Failed to load png from path '%s'", path.string().c_str());
        stbi_image_free(data);
        data = nullptr;
        return nullptr;
    }

    auto buffer = std::make_unique<CPixelBuffer>(width, height);
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            const size_t index = (static_cast<size_t>(y) * width + x) * 4;
            const uint8_t r = data[index + 0];
            const uint8_t g = data[index + 1];
            const uint8_t b = data[index + 2];
            const uint8_t a = data[index + 3];
            buffer->SetPixel(x, y, SColor(r, g, b, a));
        }
    }
    stbi_image_free(data);
    data = nullptr;
    return buffer;
}
}
