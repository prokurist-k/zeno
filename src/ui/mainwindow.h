#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMenu>
#include <qglobal.h>
#include <qnamespace.h>
#include <unordered_map>
#include <vector>

class CDocument;
class QMainWindow;
class QWidget;
class QMenuBar;
class QDockWidget;
class QTabWidget;
class QAction;
class CUICommandInfo;
class CPropertyPanel;

class CMenu : public QMenu
{
public:
    explicit CMenu(const QString& title, QWidget* parent = nullptr);
    QAction* AddCommand(const std::string& name);

private:
    struct SActionInfoMapping
    {
        QAction* action;
        const CUICommandInfo* info;
    };

    void UpdateActionStates();

    std::vector<SActionInfoMapping> action_info_mapping;
};

struct SMenuBar
{
    void Initialize(QMainWindow* main_window);

    QMenuBar* menu_bar = nullptr;
    CMenu* menu_bar_file = nullptr;
    CMenu* menu_bar_edit = nullptr;
    CMenu* menu_bar_view = nullptr;
    CMenu* menu_bar_help = nullptr;
};

class CMainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit CMainWindow(CDocument& doc, QWidget* parent = nullptr);
    virtual ~CMainWindow();

    bool IsPanelVisible(const std::string& id) const;
    bool IsPanelChecked(const std::string& id) const;
    void TogglePanel(const std::string& id);

private:
    QDockWidget* CreateDockWidget(const QString& title, QWidget* content, Qt::DockWidgetArea area, bool closable);
    void CreateTabWidget();

    void SetTool(CPropertyPanel* panel, int tool_id);

private:
    SMenuBar menu_bar;
    QTabWidget* tab_widget;

    CDocument& document;

    std::unordered_map<std::string, QDockWidget*> panels;
};

#endif // MAINWINDOW_H
