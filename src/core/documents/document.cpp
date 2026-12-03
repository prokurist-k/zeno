#include "document.h"
#include "pixelbuffer.h"
#include <memory>

CDocument::CDocument(uint32_t w, uint32_t h)
{
    pixel_buffer = std::make_unique<CPixelBuffer>(w, h);
}

CDocument::~CDocument()
{
    pixel_buffer.reset();
}
