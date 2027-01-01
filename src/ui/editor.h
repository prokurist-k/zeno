#ifndef DASHBOARD_H
#define DASHBOARD_H

#include "../core/documents/document.h"
#include "../core/tools/eraser_tool.h"
#include "../core/tools/none_tool.h"
#include "../core/tools/pencil_tool.h"
#include "../core/tools/tool.h"
#include "mainwindow.h"
#include "theme/theme_manager.h"
#include "uicommands.h"
#include <cassert>
#include <memory>
#include <qcolor.h>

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

    void SetCurrentTool(int tool_id);
    void CloseDocument(const CDocument& document);

    bool SaveDocument(CDocument& document);
    bool SaveDocumentAs(CDocument& document);

    bool Open();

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

    CDocument& GetActiveDocument() const
    {
        assert(current_tool && "Invalid document");
        return *active_document;
    }

    void SetActiveDocument(CDocument* document)
    {
        active_document = document;
    }

    class CLogRelay* GetLogRelay() const
    {
        return log_relay;
    }

    SToolSettings& GetToolSettings()
    {
        return tool_settings;
    }

private:
    CEditor() = default;

private:
    std::unique_ptr<CUICommandRegistry> registry;
    std::unique_ptr<CUICommandList> command_list;
    SToolSettings tool_settings;
    std::unique_ptr<CNoneTool> none_tool;
    std::unique_ptr<CPencilTool> pencil_tool;
    std::unique_ptr<CEraserTool> eraser_tool;
    std::unique_ptr<CThemeManager> theme_manager;
    std::unique_ptr<CMainWindow> main_window;

    std::vector<std::unique_ptr<CDocument>> documents;

    ITool* current_tool = nullptr;
    CDocument* active_document = nullptr;

    class CLogRelay* log_relay;
};

#endif // DASHBOARD_H
