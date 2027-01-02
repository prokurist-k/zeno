#ifndef NONE_TOOL_H
#define NONE_TOOL_H

#include "tool.h"

class CNoneTool : public ITool
{
public:
    virtual void OnPress(CDocument& document, const std::optional<SPointInt>& pixel) override
    {
    }
    virtual void OnMove(CDocument& document, const std::optional<SPointInt>& pixel) override
    {
    }
    virtual void OnRelease(CDocument& document) override
    {
    }
    virtual void Cancel(CDocument& document) override
    {
    }
};

#endif // NONE_TOOL_H
