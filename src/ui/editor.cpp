#include "dialogs/new_file_dialog.h"
#include "documents/document.h"
#include "editor.h"
#include "logging/log.h"
#include "logging/qtsink.h"
#include "theme/theme_manager.h"
#include "tools/eraser_tool.h"
#include "tools/none_tool.h"
#include "tools/pencil_tool.h"
#include "uicommands.h"
#include <QFileDialog>
#include <QStandardPaths>
#include <filesystem>
#include <mainwindow.h>
#include <memory>
#include <qfiledialog.h>
#include <qmessagebox.h>
#include <qt6/QtWidgets/qapplication.h>

bool CEditor::Initialize()
{
    auto sink = std::make_unique<CQtSink>();
    log_relay = &sink->GetRelay();
    CLogger::Get().RegisterSink(std::move(sink));

    ZENO_LOG(Log, "Initializing editor.")
    registry = std::make_unique<CUICommandRegistry>();
    const CUICommandInfo& new_file_cmd = registry->RegisterCommand("file.new", "&New", "Create a new file", "Ctrl+N");
    const CUICommandInfo& open_cmd = registry->RegisterCommand("file.open", "&Open...", "Open an existing file", "Ctrl+O");
    const CUICommandInfo& save_cmd = registry->RegisterCommand("file.save", "&Save", "Save the current file", "Ctrl+S");
    const CUICommandInfo& saveas_cmd = registry->RegisterCommand("file.saveas", "&SaveAs", "Save the current file", "Ctrl+Shift+S");
    const CUICommandInfo& exit_cmd = registry->RegisterCommand("file.exit", "E&xit", "Close the application", "Ctrl+Q");

    const CUICommandInfo& undo_cmd = registry->RegisterCommand("edit.undo", "&Undo", "", "Ctrl+Z");
    const CUICommandInfo& redo_cmd = registry->RegisterCommand("edit.redo", "&Redo", "", "Ctrl+Y");
    registry->RegisterCommand("edit.undohistory", "Undo History", "", "");
    registry->RegisterCommand("edit.copy", "&Copy", "", "Ctrl+C");
    registry->RegisterCommand("edit.paste", "&Paste", "", "Ctrl+V");
    registry->RegisterCommand("edit.preferences", "&Preferences...", "", "");

    const CUICommandInfo& toolbar_cmd = registry->RegisterCommand("window.toolbar", "Toolbar", "", "", CUICommandInfo::EType::Toggle);

    const CUICommandInfo& properties_cmd = registry->RegisterCommand("window.properties", "Properties", "", "", CUICommandInfo::EType::Toggle);
    const CUICommandInfo& console_cmd = registry->RegisterCommand("window.console", "Console Log", "", "", CUICommandInfo::EType::Toggle);

    registry->RegisterCommand("help.about", "About", "", "");

    command_list = std::make_unique<CUICommandList>();

    command_list->Map(open_cmd, [this]
        { Open(); }, []
        { return true; });

    command_list->Map(save_cmd, [this]
        { SaveDocument(*active_document); }, [this]
        { return active_document != nullptr; });

    command_list->Map(saveas_cmd, [this]
        { SaveDocumentAs(*active_document); }, [this]
        { return active_document != nullptr; });

    command_list->Map(exit_cmd, []
        { QApplication::quit(); }, []
        { return true; });

    command_list->Map(undo_cmd, [this]
        { GetActiveDocument().Undo(); }, [this]
        { return active_document != nullptr && GetActiveDocument().CanUndo(); });

    command_list->Map(redo_cmd, [this]
        { GetActiveDocument().Redo(); }, [this]
        { return active_document != nullptr && GetActiveDocument().CanRedo(); });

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

    none_tool = std::make_unique<CNoneTool>();
    pencil_tool = std::make_unique<CPencilTool>(tool_settings);
    eraser_tool = std::make_unique<CEraserTool>(tool_settings);

    theme_manager = std::make_unique<CThemeManager>();
    theme_manager->SetTheme(ETheme::Dark);

    main_window = std::make_unique<CMainWindow>();

    command_list->Map(new_file_cmd, [this]
        {
            CNewFileDialog dialog(main_window.get());
            if (dialog.exec() == QDialog::Accepted)
            {
                const int width = dialog.GetWidth();
                const int height = dialog.GetHeight();

                documents.push_back(std::make_unique<CDocument>(width, height));
                main_window->AddDocumentTab(*documents.back());
            } }, []
        { return true; });

    main_window->show();

    ZENO_LOG(Log, "Editor initialized successfully.")
    return true;
}

void CEditor::SetCurrentTool(int tool_id)
{
    switch (tool_id)
    {
    case -1:
        current_tool = none_tool.get();
        break;
    case 0:
        current_tool = pencil_tool.get();
        break;
    case 1:
        current_tool = eraser_tool.get();
        break;
    }
}

void CEditor::CloseDocument(const CDocument& document)
{
    if (active_document == &document)
    {
        active_document = nullptr;
    }

    std::erase_if(documents, [&document](const auto& doc_ptr)
        { return doc_ptr.get() == &document; });
}

bool CEditor::SaveDocument(CDocument& document)
{
    if (document.HasFilePath())
    {
        return document.Save(*document.GetFilePath());
    }
    return SaveDocumentAs(document);
}

bool CEditor::SaveDocumentAs(CDocument& document)
{
    QString dir = "";
    if (document.HasFilePath())
    {
        dir = QString::fromStdString(document.GetFilePath()->string());
    }
    else
    {
        dir = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation);
    }
    QString selected_path = QFileDialog::getSaveFileName(main_window.get(), "Save File", dir, "Images (*.png)");
    if (selected_path.isEmpty())
    {
        return false;
    }

    std::filesystem::path file_path(selected_path.toStdString());
    if (!file_path.has_extension())
    {
        file_path.replace_extension(".png");
    }
    return document.Save(file_path);
}

bool CEditor::Open()
{
    QString dir = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation);
    QString selected_path = QFileDialog::getOpenFileName(main_window.get(), "Open Image", dir, "Image Files (*.png)");
    if (selected_path.isEmpty())
    {
        return false;
    }
    std::filesystem::path file_path(selected_path.toStdString());
    std::unique_ptr<CDocument> document = CDocument::LoadFromFile(file_path);
    if (document == nullptr)
    {
        QMessageBox::critical(main_window.get(), "Error", "Failed to open image.");
        return false;
    }

    documents.push_back(std::move(document));
    main_window->AddDocumentTab(*documents.back());
    return true;
}

void CEditor::Shutdown()
{
    ZENO_LOG(Log, "Shutting down editor.")
    main_window.reset();
    theme_manager.reset();
    eraser_tool.reset();
    pencil_tool.reset();
    none_tool.reset();
    command_list.reset();
    registry.reset();
}
