#ifndef COMMAND_H
#define COMMAND_H

#include <memory>
#include <vector>

class IEditAction
{
public:
    virtual ~IEditAction() = default;

    virtual void Execute() = 0;
    virtual void Undo() = 0;
};

class CUndoStack
{
public:
    void Push(std::unique_ptr<IEditAction> action);
    bool CanUndo() const;
    bool CanRedo() const;
    void Undo();
    void Redo();

private:
    std::vector<std::unique_ptr<IEditAction>> actions;
    size_t position = 0;
};

#endif // COMMAND_H
