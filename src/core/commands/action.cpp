#include "action.h"
#include "logging/log.h"
#include <memory>

void CUndoStack::Push(std::unique_ptr<IEditAction> action)
{
    actions.erase(actions.begin() + position, actions.end());
    actions.emplace_back(std::move(action));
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
        ZENO_LOG(Log, "Nothing to undo.")
        return;
    }
    position--;
    actions[position]->Undo();
}

void CUndoStack::Redo()
{
    if (!CanRedo())
    {
        ZENO_LOG(Log, "Nothing to redo.")
        return;
    }
    actions[position]->Execute();
    position++;
}
