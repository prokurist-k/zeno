#include "editor.h"
#include "logging/log.h"
#include "logging/qtsink.h"
#include "pixelbuffer.h"
#include "theme/theme_manager.h"
#include "tools/pencil_tool.h"
#include "tools/tool.h"
#include "uicommands.h"
#include <mainwindow.h>
#include <memory>
#include <qmessagebox.h>
#include <qt6/QtWidgets/qapplication.h>

bool CEditor::Initialize()
{
    auto sink = std::make_unique<CQtSink>();
    log_relay = &sink->GetRelay();
    CLogger::Get().RegisterSink(std::move(sink));

    ZENO_LOG(Log, "Initializing editor.")
    registry = std::make_unique<CUICommandRegistry>();
    registry->RegisterCommand("file.new", "&New", "Create a new file", "Ctrl+N");
    registry->RegisterCommand("file.open", "&Open...", "Open an existing file", "Ctrl+O");
    registry->RegisterCommand("file.save", "&Save", "Save the current file", "Ctrl+S");
    const CUICommandInfo& exit_cmd = registry->RegisterCommand("file.exit", "E&xit", "Close the application", "Ctrl+Q");

    registry->RegisterCommand("edit.undo", "&Undo", "", "Ctrl+Z");
    registry->RegisterCommand("edit.redo", "&Redo", "", "Ctrl+Y");
    registry->RegisterCommand("edit.undohistory", "Undo History", "", "");
    registry->RegisterCommand("edit.copy", "&Copy", "", "Ctrl+C");
    registry->RegisterCommand("edit.paste", "&Paste", "", "Ctrl+V");
    registry->RegisterCommand("edit.preferences", "&Preferences...", "", "Ctrl+V");

    const CUICommandInfo& toolbar_cmd = registry->RegisterCommand("window.toolbar", "Toolbar", "", "", CUICommandInfo::EType::Toggle);

    const CUICommandInfo& properties_cmd = registry->RegisterCommand("window.properties", "Properties", "", "", CUICommandInfo::EType::Toggle);
    const CUICommandInfo& console_cmd = registry->RegisterCommand("window.console", "Console Log", "", "", CUICommandInfo::EType::Toggle);

    registry->RegisterCommand("help.about", "About", "", "");

    command_list = std::make_unique<CUICommandList>();

    command_list->Map(exit_cmd, []
        { QApplication::quit(); }, []
        { return true; });

    command_list->Map(toolbar_cmd, [this]
        { main_window->TogglePanel("window.toolbar"); }, []
        { return true; }, [this]
        { return main_window->IsPanelVisible("window.toolbar"); });

    command_list->Map(properties_cmd, [this]
        { main_window->TogglePanel("window.properties"); }, []
        { return true; }, [this]
        { return main_window->IsPanelVisible("window.properties"); });

    command_list->Map(console_cmd, [this]
        { main_window->TogglePanel("window.console"); }, []
        { return true; }, [this]
        { return main_window->IsPanelVisible("window.console"); });

    pixel_buffer = std::make_unique<CPixelBuffer>(32, 32);

    context = std::make_unique<SToolContext>(*pixel_buffer);
    pencil_tool = std::make_unique<CPencilTool>(*context);
    SetCurrentTool(*pencil_tool);

    theme_manager = std::make_unique<CThemeManager>();
    theme_manager->SetTheme(ETheme::Dark);

    main_window = std::make_unique<CMainWindow>(*pixel_buffer);
    main_window->show();

    ZENO_LOG(Log, "Editor initialized successfully.")
    return true;
}

void CEditor::Shutdown()
{
    ZENO_LOG(Log, "Shutting down editor.")
    main_window.reset();
    theme_manager.reset();
    pencil_tool.reset();
    context.reset();
    pixel_buffer.reset();
    command_list.reset();
    registry.reset();
}
