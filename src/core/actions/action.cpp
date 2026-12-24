#include "action.h"

void CUndoStack::Push(std::unique_ptr<IEditAction> action)
{
    actions.erase(actions.begin() + position, actions.end());
    actions.emplace_back(std::move(action));

    if (saved_index.has_value() && *saved_index > position)
    {
        saved_index = std::nullopt;
    }

    position = actions.size();
}

bool CUndoStack::CanUndo() const
{
    return position > 0;
}

bool CUndoStack::CanRedo() const
{
    return position < actions.size();
}

void CUndoStack::Undo()
{
    if (!CanUndo())
    {
        return;
    }
    position--;
    actions[position]->Undo();
}

void CUndoStack::Redo()
{
    if (!CanRedo())
    {
        return;
    }
    actions[position]->Execute();
    position++;
}

void CUndoStack::MarkClean()
{
    saved_index = position;
}

bool CUndoStack::IsClean() const
{
    return saved_index.has_value() && *saved_index == position;
}
