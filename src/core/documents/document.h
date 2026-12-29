#ifndef DOCUMENT_H
#define DOCUMENT_H

#include "../actions/action.h"
#include "../pixelbuffer.h"
#include <cassert>
#include <cstdint>
#include <functional>
#include <memory>

class CDocument
{
public:
    explicit CDocument(std::unique_ptr<CPixelBuffer> buffer);
    CDocument(uint32_t w, uint32_t h);
    ~CDocument();

    CPixelBuffer& GetPixelBuffer() const
    {
        assert(pixel_buffer && "Invalid pixel buffer");
        return *pixel_buffer;
    }

    const CPixelBuffer& GetPixelBufferConst() const
    {
        assert(pixel_buffer && "Invalid pixel buffer");
        return *pixel_buffer;
    }

    void SetOnChanged(std::function<void()> func);
    void NotifyChanged();

    void PushAction(std::unique_ptr<IEditAction> action);

    bool CanUndo() const;
    bool CanRedo() const;

    void Undo();
    void Redo();

    bool IsDirty() const;
    void MarkClean();

    const std::string& GetName() const;
    void SetName(const std::string& new_name);

private:
    std::unique_ptr<CPixelBuffer> pixel_buffer;

    CUndoStack undo_stack;

    std::function<void()> on_changed;
    std::string name;
};

#endif // DOCUMENT_H
