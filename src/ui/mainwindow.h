#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "../core/pixelbuffer.h"
#include <QMainWindow>
#include <QMenu>
#include <qglobal.h>
#include <qnamespace.h>

class QMainWindow;
class QWidget;
class QMenuBar;
class QDockWidget;
class QTabWidget;

class CMenu : public QMenu
{
public:
    explicit CMenu(const QString& title, QWidget* parent = nullptr);
    QAction* AddCommand(const std::string& name);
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
    explicit CMainWindow(const CPixelBuffer& pixel_buffer, QWidget* parent = nullptr);
    virtual ~CMainWindow() = default;

private:
    void CreateDockWidget(const QString& title, QWidget* context, Qt::DockWidgetArea area);
    void CreateTabWidget();

private:
    SMenuBar menu_bar;
    QTabWidget* tab_widget;
};

#endif // MAINWINDOW_H
