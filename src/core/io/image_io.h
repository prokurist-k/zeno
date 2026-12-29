#ifndef IMAGE_IO_H
#define IMAGE_IO_H

#include "pixelbuffer.h"
#include <filesystem>

namespace ImageIO
{
bool SavePng(const std::filesystem::path& path, const CPixelBuffer& buffer);
std::unique_ptr<CPixelBuffer> LoadImage(const std::filesystem::path& path);
}

#endif // IMAGE_IO_H
