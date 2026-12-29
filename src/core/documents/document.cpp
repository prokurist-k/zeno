#include "document.h"
#include "io/image_io.h"
#include "logging/log.h"
#include "pixelbuffer.h"
#include <algorithm>
#include <memory>

CDocument::CDocument(std::unique_ptr<CPixelBuffer> buffer)
    : pixel_buffer(std::move(buffer))
    , name("untitled.png")
{
    assert(pixel_buffer != nullptr);
}

CDocument::CDocument(uint32_t w, uint32_t h)
    : CDocument(std::make_unique<CPixelBuffer>(w, h))
{
}

CDocument::~CDocument()
{
    pixel_buffer.reset();
}

void CDocument::SetOnChanged(std::function<void()> func)
{
    on_changed = std::move(func);
}

void CDocument::NotifyChanged()
{
    if (on_changed)
    {
        on_changed();
    }
}

void CDocument::PushAction(std::unique_ptr<IEditAction> action)
{
    undo_stack.Push(std::move(action));
    NotifyChanged();
}

bool CDocument::CanUndo() const
{
    return undo_stack.CanUndo();
}

bool CDocument::CanRedo() const
{
    return undo_stack.CanRedo();
}

void CDocument::Undo()
{
    if (!CanUndo())
    {
        return;
    }

    undo_stack.Undo();
    NotifyChanged();
}

void CDocument::Redo()
{
    if (!CanRedo())
    {
        return;
    }

    undo_stack.Redo();
    NotifyChanged();
}

bool CDocument::IsDirty() const
{
    return !undo_stack.IsClean();
}

void CDocument::MarkClean()
{
    undo_stack.MarkClean();
    NotifyChanged();
}

const std::string& CDocument::GetName() const
{
    return name;
}

void CDocument::SetName(const std::string& new_name)
{
    name = new_name;
}

bool CDocument::Save(const std::filesystem::path& path)
{
    if (!ImageIO::SavePng(path, *pixel_buffer))
    {
        ZENO_LOG(Error, "Failed to save document '%s to path '%s'", GetName().c_str(), path.string().c_str());
        return false;
    }

    file_path = path;
    name = path.filename().string();

    MarkClean();
    ZENO_LOG(Log, "Saved document '%s to path '%s'", GetName().c_str(), path.string().c_str())
    return true;
}

/*static*/ std::unique_ptr<CDocument> CDocument::LoadFromFile(const std::filesystem::path& path)
{
    std::unique_ptr<CPixelBuffer> buffer = ImageIO::LoadImage(path);
    if (buffer == nullptr)
    {
        return nullptr;
    }

    auto document = std::make_unique<CDocument>(std::move(buffer));
    document->SetFilePath(path);
    document->SetName(path.string());

    return document;
}
