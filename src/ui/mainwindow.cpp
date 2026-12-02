#include "canvaswidget.h"
#include "editor.h"
#include "logging/log.h"
#include "logging/qtsink.h"
#include "mainwindow.h"
#include "panels/output_log_panel.h"
#include "panels/property_panel.h"
#include "panels/tool_panel.h"
#include "uicommands.h"
#include <QMainWindow>
#include <QMenu>
#include <QMenuBar>
#include <QWidget>
#include <qaction.h>
#include <qdockwidget.h>
#include <qglobal.h>
#include <qkeysequence.h>
#include <qmainwindow.h>
#include <qnamespace.h>
#include <qtabwidget.h>
#include <qwidget.h>

CMenu::CMenu(const QString& title, QWidget* parent)
    : QMenu(title, parent)
{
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
    action->setText(QString::fromStdString(command_info->GetLabel()));
    action->setToolTip(QString::fromStdString(command_info->GetTooltip()));
    action->setShortcut(QKeySequence::fromString(QString::fromStdString(command_info->GetShortcut())));

    connect(action, &QAction::triggered, this, [command_info]
        { CEditor::Get().GetUICommandList().Execute(*command_info); });

    addAction(action);
    return action;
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
    menu_bar_view = new CMenu("&View", menu_bar);
    menu_bar_help = new CMenu("&Help", menu_bar);
    // menu_bar_help->AddCommand("about.help");

    menu_bar->addMenu(menu_bar_file);
    menu_bar->addMenu(menu_bar_edit);
    menu_bar->addMenu(menu_bar_view);
    menu_bar->addMenu(menu_bar_help);
}

CMainWindow::CMainWindow(const CPixelBuffer& pixel_buffer, QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("zeno pixel editor");
    resize(1280, 720);
    menu_bar.Initialize(this);

    auto tab_widget = new QTabWidget(this);
    tab_widget->setDocumentMode(true);
    tab_widget->setTabsClosable(true);
    tab_widget->setMovable(true);
    tab_widget->setElideMode(Qt::ElideRight);
    tab_widget->addTab(new CCanvasWidget(pixel_buffer), "untitled.png");

    setCentralWidget(tab_widget);
    CreateDockWidget("", new CToolPanel(this), Qt::LeftDockWidgetArea);
    CreateDockWidget("Properties", new CPropertyPanel(this), Qt::RightDockWidgetArea);
    auto output_log_panel = new COutputLogPanel();
    CreateDockWidget("Output Log", output_log_panel, Qt::BottomDockWidgetArea);

    connect(CEditor::Get().GetLogRelay(), &CLogRelay::MessageLogged, output_log_panel, [output_log_panel](int level, const QString& text)
        { output_log_panel->AddLogMessage(static_cast<ELogLevel>(level), text.toStdString()); });

    output_log_panel->AddLogMessage(ELogLevel::Log, "Hello, this is a log message!");
}

void CMainWindow::CreateDockWidget(const QString& title, QWidget* context, Qt::DockWidgetArea area)
{
    auto dock = new QDockWidget(title, this);
    dock->setWidget(context);
    dock->setFeatures(QDockWidget::NoDockWidgetFeatures);
    dock->setAllowedAreas(Qt::LeftDockWidgetArea);
    dock->setTitleBarWidget(new QWidget(dock));
    addDockWidget(area, dock);
}

void CMainWindow::CreateTabWidget()
{
}
