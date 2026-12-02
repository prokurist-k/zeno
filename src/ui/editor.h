#ifndef DASHBOARD_H
#define DASHBOARD_H

#include "../core/pixelbuffer.h"
#include "../core/tools/pencil_tool.h"
#include "../core/tools/tool.h"
#include "mainwindow.h"
#include "theme/theme_manager.h"
#include "uicommands.h"
#include <cassert>
#include <memory>

class CEditor
{
public:
    CEditor(const CEditor&) = delete;
    CEditor& operator=(const CEditor&) = delete;

    CEditor(CEditor&&) = delete;
    CEditor& operator=(CEditor&&) = delete;

    static CEditor& Get()
    {
        static CEditor editor;
        return editor;
    }

    bool Initialize();
    void Shutdown();

    CUICommandRegistry& GetUICommandRegistry() const
    {
        assert(registry && "Invalid registry");
        return *registry;
    }

    CUICommandList& GetUICommandList() const
    {
        assert(command_list && "Invalid command list");
        return *command_list;
    }

    ITool& GetCurrentTool() const
    {
        assert(current_tool && "Invalid command list");
        return *current_tool;
    }

    void SetCurrentTool(ITool& tool)
    {
        current_tool = &tool;
    }

    class CLogRelay* GetLogRelay() const
    {
        return log_relay;
    }

private:
    CEditor() = default;

private:
    std::unique_ptr<CUICommandRegistry> registry;
    std::unique_ptr<CUICommandList> command_list;
    std::unique_ptr<CPixelBuffer> pixel_buffer;
    std::unique_ptr<SToolContext> context;
    std::unique_ptr<CPencilTool> pencil_tool;
    std::unique_ptr<CThemeManager> theme_manager;
    std::unique_ptr<CMainWindow> main_window;

    ITool* current_tool = nullptr;

    class CLogRelay* log_relay;
};

#endif // DASHBOARD_H
