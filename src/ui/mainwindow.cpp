#include "canvaswidget.h"
#include "documents/document.h"
#include "editor.h"
#include "logging/log.h"
#include "logging/qtsink.h"
#include "mainwindow.h"
#include "math/point.h"
#include "panels/output_log_panel.h"
#include "panels/property_panel.h"
#include "panels/tool_panel.h"
#include "uicommands.h"
#include <QAction>
#include <QDockWidget>
#include <QKeySequence>
#include <QLabel>
#include <QMainWindow>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QShortcut>
#include <QStatusBar>
#include <QStyle>
#include <QTabBar>
#include <QTabWidget>
#include <QWidget>
#include <QtGlobal>
#include <cmath>
#include <cstdint>
#include <optional>
#include <string>

CMenu::CMenu(const QString& title, QWidget* parent)
    : QMenu(title, parent)
{
    connect(this, &QMenu::aboutToShow, this, &CMenu::UpdateActionStates);
}

QAction* CMenu::AddCommand(const std::string& name)
{
    const CUICommandInfo* command_info = CEditor::Get().GetUICommandRegistry().GetCommand(name);
    assert(command_info && "Unknown command id");
    if (!command_info)
    {
        ZENO_LOG(Warning, "Cannot add menu command '%s': command is not registered.", name.c_str());
        return nullptr;
    }

    QAction* action = new QAction(this);
    action->setCheckable(command_info->GetType() == CUICommandInfo::EType::Toggle);
    action->setText(QString::fromStdString(command_info->GetLabel()));
    action->setToolTip(QString::fromStdString(command_info->GetTooltip()));
    action->setShortcut(QKeySequence::fromString(QString::fromStdString(command_info->GetShortcut())));

    connect(action, &QAction::triggered, this, [command_info]
        { CEditor::Get().GetUICommandList().Execute(*command_info); });

    addAction(action);
    action_info_mapping.emplace_back(action, command_info);
    return action;
}

void CMenu::UpdateActionStates()
{
    const CEditor& editor = CEditor::Get();
    for (const auto& mapping : action_info_mapping)
    {
        const bool is_executable = editor.GetUICommandList().CanExecute(*mapping.info);
        mapping.action->setEnabled(is_executable);

        if (mapping.action->isCheckable())
        {
            const bool is_checked = editor.GetUICommandList().IsChecked(*mapping.info);
            mapping.action->setChecked(is_checked);
        }
    }
}

void SMenuBar::Initialize(QMainWindow* main_window)
{
    menu_bar = new QMenuBar(main_window);
    main_window->setMenuBar(menu_bar);

    menu_bar_file = new CMenu("&File", menu_bar);
    menu_bar_file->AddCommand("file.new");
    menu_bar_file->AddCommand("file.open");
    menu_bar_file->AddCommand("file.save");
    menu_bar_file->addSeparator();
    menu_bar_file->AddCommand("file.exit");

    menu_bar_edit = new CMenu("&Edit", menu_bar);
    menu_bar_edit->AddCommand("edit.undo");
    menu_bar_edit->AddCommand("edit.redo");
    menu_bar_edit->AddCommand("edit.undohistory");
    menu_bar_edit->AddCommand("edit.copy");
    menu_bar_edit->AddCommand("edit.paste");
    menu_bar_edit->AddCommand("edit.preferences");
    menu_bar_view = new CMenu("&Window", menu_bar);

    menu_bar_view->AddCommand("window.toolbar");
    menu_bar_view->AddCommand("window.properties");
    menu_bar_view->AddCommand("window.console");

    menu_bar_help = new CMenu("&Help", menu_bar);
    // menu_bar_help->AddCommand("about.help");

    menu_bar->addMenu(menu_bar_file);
    menu_bar->addMenu(menu_bar_edit);
    menu_bar->addMenu(menu_bar_view);
    menu_bar->addMenu(menu_bar_help);
}

CMainWindow::CMainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("zeno pixel editor");
    resize(1280, 720);
    menu_bar.Initialize(this);

    mode_label = new QLabel();
    mode_label->setObjectName("ModeLabel");
    statusBar()->addWidget(mode_label);

    auto add_status_label = [this](const QString& initial_text, const QString& sample_text) -> QLabel*
    {
        auto* label = new QLabel(initial_text, this);
        statusBar()->addPermanentWidget(label);
        label->ensurePolished();

        const QFontMetrics fm(label->font());
        label->setFixedWidth(fm.horizontalAdvance(sample_text) + 16);
        label->setAlignment(Qt::AlignCenter);
        return label;
    };

    coords_label = add_status_label("--", "(9999 | 9999)");
    zoom_label = add_status_label("--", "99999%");
    size_label = add_status_label("--", "4096 x 4096 px");

    tab_widget = new QTabWidget(this);
    tab_widget->setDocumentMode(true);
    tab_widget->setTabsClosable(true);
    tab_widget->setMovable(true);
    tab_widget->setElideMode(Qt::ElideRight);
    QObject::connect(tab_widget, &QTabWidget::currentChanged, this, [this](int index)
        {
        if (auto* canvas = qobject_cast<CCanvasWidget*>(tab_widget->widget(index)))
        {
            CEditor::Get().SetActiveDocument(&canvas->GetDocument());
            canvas->UpdateStatusBarValues();
            coords_label->setText("--");
        }
        else
        {
            CEditor::Get().SetActiveDocument(nullptr);
        } });

    QObject::connect(tab_widget, &QTabWidget::tabCloseRequested, this, [this](int index)
        { if(auto* canvas = qobject_cast<CCanvasWidget*>(tab_widget->widget(index)))
        {
            CDocument& document = canvas->GetDocument();
            if(document.IsDirty())
            {
                int result = QMessageBox::warning(this, tr("zeno"),
                                               tr("The document has been modified.\n"
                                                  "Do you want to save your changes?"),
                                               QMessageBox::Save | QMessageBox::Discard
                                               | QMessageBox::Cancel,
                                               QMessageBox::Save);
                switch (result)
                {
                    case QMessageBox::Save:
                        ZENO_LOG(Log, "Save document %s", document.GetName().c_str())
                        if (!CEditor::Get().SaveDocument(document))
                        {
                            return;
                        }
                    case QMessageBox::Discard:
                        ZENO_LOG(Log, "Discard save for document %s", document.GetName().c_str())
                        break;
                    case QMessageBox::Cancel:
                        ZENO_LOG(Log, "Cancel save for document %s", document.GetName().c_str())
                        return;
                    default:
                        return; // Should never be reached
                }
            }

            tab_widget->removeTab(index);
            delete canvas;
            CEditor::Get().CloseDocument(document);
        } });

    setCentralWidget(tab_widget);
    tool_panel = new CToolPanel(this);
    property_panel = new CPropertyPanel(this);
    panels.try_emplace("window.toolbar", CreateDockWidget("Tools", tool_panel, Qt::LeftDockWidgetArea, true));
    panels.try_emplace("window.properties", CreateDockWidget("Properties", property_panel, Qt::RightDockWidgetArea, true));
    auto output_log_panel = new COutputLogPanel();

    panels.try_emplace("window.console", CreateDockWidget("Output Log", output_log_panel, Qt::BottomDockWidgetArea, true));

    connect(CEditor::Get().GetLogRelay(), &CLogRelay::MessageLogged, output_log_panel, [output_log_panel](int level, const QString& text)
        { output_log_panel->AddLogMessage(static_cast<ELogLevel>(level), text.toStdString()); });

    SetTool(property_panel, 0);
    connect(tool_panel, &CToolPanel::ToolSelected, this, [this](int tool_id)
        { SetTool(property_panel, tool_id); });

    auto* esc_shortcut = new QShortcut(QKeySequence(Qt::Key_Escape), this);
    connect(esc_shortcut, &QShortcut::activated, this, [this]()
        { SetTool(property_panel, -1); });
}

bool CMainWindow::IsPanelVisible(const std::string& id) const
{
    auto panel = panels.find(id);
    if (panel == panels.end())
    {
        ZENO_LOG(Warning, "No panel with id '%s' was found.", id.c_str())
        return false;
    }
    return !panel->second->isHidden();
}

bool CMainWindow::IsPanelChecked(const std::string& id) const
{
    return true;
}

void CMainWindow::TogglePanel(const std::string& id)
{
    auto panel = panels.find(id);
    if (panel == panels.end())
    {
        ZENO_LOG(Warning, "No panel with id '%s' was found.", id.c_str())
        return;
    }
    const bool is_hidden = panel->second->isHidden();
    panel->second->setHidden(!is_hidden);
}

void CMainWindow::AddDocumentTab(CDocument& document)
{
    CCanvasWidget* canvas = new CCanvasWidget(document);

    connect(canvas, &CCanvasWidget::OnCursorPositionChanged, this, [this, canvas](std::optional<SPointInt> pixel)
        {
            if (tab_widget->currentWidget() != canvas)
            {
                return;
            }

            QString label_text = "--";
            if(pixel.has_value())
            {
                label_text = QString("(%1 | %2)").arg(pixel->x).arg(pixel->y);
            }
            coords_label->setText(label_text); });

    connect(canvas, &CCanvasWidget::OnZoomChanged, this, [this](double zoom)
        {
            const double zoom_percent = zoom * 100.0;
            QString label_text = QString("%1%").arg(qRound(zoom_percent));
            zoom_label->setText(label_text); });

    connect(canvas, &CCanvasWidget::OnSizeChanged, this, [this, &document](SPointInt size)
        {
        const int32_t w = document.GetPixelBufferConst().GetWidth();
        const int32_t h = document.GetPixelBufferConst().GetHeight();
        size_label->setText(QString("%1x%2").arg(w).arg(h)); });

    document.SetOnChanged([this, canvas]
        {
            canvas->update();

            const int index = tab_widget->indexOf(canvas);
            if (index == -1)
            {
                ZENO_LOG(Warning, "Widget cannot be found.")
                return;
            }

            CDocument& document = canvas->GetDocument();
            QString title = QString::fromStdString(document.GetName());
            if (document.IsDirty())
            {
                title.append("*");
            }
            tab_widget->setTabText(index, title); });

    tab_widget->addTab(canvas, QString::fromStdString(document.GetName()));
    tab_widget->setCurrentWidget(canvas);
    CEditor::Get().SetActiveDocument(&document);

    canvas->UpdateStatusBarValues();
}

QDockWidget* CMainWindow::CreateDockWidget(const QString& title, QWidget* content, Qt::DockWidgetArea area, bool closable)
{
    auto dock = new QDockWidget(title, this);
    dock->setObjectName(title);
    dock->setAllowedAreas(area);
    dock->setFeatures(closable ? QDockWidget::DockWidgetClosable : QDockWidget::NoDockWidgetFeatures);

    dock->setTitleBarWidget(new QWidget(dock));

    auto tabs = new QTabWidget(dock);
    tabs->setDocumentMode(true);
    tabs->tabBar()->setExpanding(false);
    tabs->addTab(content, title);

    if (closable)
    {
        tabs->setTabsClosable(true);
        connect(tabs, &QTabWidget::tabCloseRequested, dock,
            [dock](int)
            {
                dock->close();
            });
    }

    dock->setWidget(tabs);
    addDockWidget(area, dock);
    return dock;
}

void CMainWindow::CreateTabWidget()
{
}

void CMainWindow::SetTool(CPropertyPanel* panel, int tool_id)
{
    CEditor::Get().SetCurrentTool(tool_id);
    panel->SwitchPropertyToolPanel(tool_id);
    tool_panel->SetActiveTool(tool_id);
    mode_label->setText(ToolIdToQString(tool_id));
    mode_label->setProperty("editing", tool_id != -1);
    mode_label->style()->unpolish(mode_label);
    mode_label->style()->polish(mode_label);
}

QString CMainWindow::ToolIdToQString(int tool_id) const
{
    switch (tool_id)
    {
    case -1:
        return "-- NORMAL --";
    case 0:
        return "-- PENCIL --";
    case 1:
        return "-- ERASER --";
    }
    return "-- UNKNOWN MODE --";
}
