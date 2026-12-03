#ifndef DOCUMENT_H
#define DOCUMENT_H

#include "commands/action.h"
#include "pixelbuffer.h"
#include <cstdint>
#include <memory>
class CDocument
{
public:
    CDocument(uint32_t w, uint32_t h);
    ~CDocument();

private:
    std::unique_ptr<CPixelBuffer> pixel_buffer;

    CUndoStack undo_stack;
};

#endif // DOCUMENT_H
