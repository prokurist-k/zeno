#include "actions/action.h"
#include "documents/document.h"
#include "pixelbuffer.h"
#include <functional>
#include <gtest/gtest.h>
#include <memory>

#define DOCUMENT_WIDTH 16
#define DOCUMENT_HEIGHT 16
namespace
{
class DummyAction : public IEditAction
{
public:
    virtual void Execute() override
    {
    }

    virtual void Undo() override
    {
    }
};
}

class DocumentTest : public testing::Test
{
protected:
    CDocument document { DOCUMENT_WIDTH, DOCUMENT_HEIGHT };
};

TEST_F(DocumentTest, InitialState)
{
    CPixelBuffer buffer = document.GetPixelBuffer();
    const int32_t width = buffer.GetWidth();
    EXPECT_EQ(width, DOCUMENT_WIDTH);
    const int32_t height = buffer.GetHeight();
    EXPECT_EQ(height, DOCUMENT_HEIGHT);

    EXPECT_EQ("untitled.png", document.GetName());

    EXPECT_FALSE(document.CanUndo());
    EXPECT_FALSE(document.CanRedo());
    EXPECT_FALSE(document.IsDirty());
}

TEST_F(DocumentTest, SetAndGetName)
{
    const std::string expected_name = "hero.png";
    document.SetName(expected_name);
    const std::string name = document.GetName();

    EXPECT_EQ(name, expected_name);
}

TEST_F(DocumentTest, DirtyAndUndoRedoFlow)
{
    document.PushAction(std::make_unique<DummyAction>());
    EXPECT_TRUE(document.IsDirty());
    EXPECT_TRUE(document.CanUndo());

    document.Undo();
    EXPECT_FALSE(document.IsDirty());
    EXPECT_TRUE(document.CanRedo());

    document.Redo();
    EXPECT_TRUE(document.IsDirty());

    document.MarkClean();
    EXPECT_FALSE(document.IsDirty());
}

TEST_F(DocumentTest, OnChangedCallbackFires)
{
    int call_count = 0;
    document.SetOnChanged([&call_count]
        { ++call_count; });

    document.PushAction(std::make_unique<DummyAction>());
    EXPECT_EQ(call_count, 1);

    document.Undo();
    EXPECT_EQ(call_count, 2);

    document.Redo();
    EXPECT_EQ(call_count, 3);

    document.MarkClean();
    EXPECT_EQ(call_count, 4);

    document.Redo();
    EXPECT_EQ(call_count, 4);
}

TEST_F(DocumentTest, ModificationsWithoutCallbackDoNotCrash)
{
    EXPECT_NO_THROW(document.PushAction(std::make_unique<DummyAction>()));
    EXPECT_NO_THROW(document.Undo());
    EXPECT_NO_THROW(document.Redo());
    EXPECT_NO_THROW(document.MarkClean());
}
