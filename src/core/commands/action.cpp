#include "action.h"
#include <memory>

void CUndoStack::Push(std::unique_ptr<IEditAction> action)
{
    actions.emplace_back(std::move(action));
}

bool CUndoStack::CanUndo() const
{
    return false;
}

bool CUndoStack::CanRedo() const
{
    return true;
}

void CUndoStack::Undo()
{
}

void CUndoStack::Redo()
{
}
