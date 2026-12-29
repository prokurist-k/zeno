#include "actions/action.h"
#include <cstdint>
#include <gtest/gtest.h>
#include <memory>

namespace
{
class DummyAction : public IEditAction
{
public:
    DummyAction(int32_t& id)
        : index(id)
    {
    }

    virtual void Execute() override
    {
        index++;
    }
    virtual void Undo() override
    {
        index--;
    }

    int32_t& index;
};
}

class UndoStackTest : public testing::Test
{
protected:
    void ExecuteAndPushDummy()
    {
        auto action = std::make_unique<DummyAction>(counter);
        action->Execute();
        undo_stack.Push(std::move(action));
    }

    CUndoStack undo_stack;
    int32_t counter = 0;
};

TEST_F(UndoStackTest, EmptyStackCanNotUndoOrRedo)
{
    EXPECT_FALSE(undo_stack.CanUndo());
    EXPECT_FALSE(undo_stack.CanRedo());

    undo_stack.Undo();
    undo_stack.Redo();

    EXPECT_EQ(counter, 0);
}

TEST_F(UndoStackTest, StackCanUndoAndRedoOneEntry)
{
    ExecuteAndPushDummy();

    EXPECT_TRUE(undo_stack.CanUndo());
    EXPECT_FALSE(undo_stack.CanRedo());

    undo_stack.Undo();
    EXPECT_EQ(counter, 0);

    EXPECT_FALSE(undo_stack.CanUndo());
    EXPECT_TRUE(undo_stack.CanRedo());

    undo_stack.Redo();
    EXPECT_EQ(counter, 1);

    EXPECT_TRUE(undo_stack.CanUndo());
    EXPECT_FALSE(undo_stack.CanRedo());
}

TEST_F(UndoStackTest, PushAfterUndoClearsRedoHistory)
{
    ExecuteAndPushDummy();
    ExecuteAndPushDummy();
    EXPECT_EQ(counter, 2);

    undo_stack.Undo();
    EXPECT_EQ(counter, 1);
    EXPECT_TRUE(undo_stack.CanRedo());

    ExecuteAndPushDummy();
    EXPECT_EQ(counter, 2);
    EXPECT_FALSE(undo_stack.CanRedo());
    EXPECT_TRUE(undo_stack.CanUndo());

    undo_stack.Undo();
    undo_stack.Undo();
    EXPECT_EQ(counter, 0);
    EXPECT_FALSE(undo_stack.CanUndo());
}

TEST_F(UndoStackTest, IsCleanTracksSavedStateAndUndoRedo)
{
    EXPECT_TRUE(undo_stack.IsClean());

    ExecuteAndPushDummy();
    EXPECT_FALSE(undo_stack.IsClean());

    undo_stack.Undo();
    EXPECT_TRUE(undo_stack.IsClean());

    undo_stack.Redo();
    EXPECT_FALSE(undo_stack.IsClean());

    undo_stack.MarkClean();
    EXPECT_TRUE(undo_stack.IsClean());
}

TEST_F(UndoStackTest, OverwritingSavedBranchKeepsStackDirty)
{
    ExecuteAndPushDummy();
    undo_stack.MarkClean();
    EXPECT_TRUE(undo_stack.IsClean());

    undo_stack.Undo();
    EXPECT_FALSE(undo_stack.IsClean());

    ExecuteAndPushDummy();
    EXPECT_FALSE(undo_stack.IsClean());

    undo_stack.Undo();
    EXPECT_FALSE(undo_stack.IsClean());

    undo_stack.MarkClean();
    EXPECT_TRUE(undo_stack.IsClean());
}
