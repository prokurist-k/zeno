#ifndef TOOL_PANEL_H
#define TOOL_PANEL_H

#include <qglobal.h>
#include <qtoolbutton.h>
#include <qwidget.h>

class QToolButton;
class QButtonGroup;
class QVBoxLayout;

class CToolButton : public QToolButton
{
public:
    explicit CToolButton(const QString& tool_name, const QIcon& tool_icon, const QString& tool_tip, QWidget* parent = nullptr);
};

class CToolPanel : public QWidget
{
    Q_OBJECT

public:
    explicit CToolPanel(QWidget* parent = nullptr);
    void SetActiveTool(int tool_id);

signals:
    void ToolSelected(int id);

private:
    QButtonGroup* button_group;

    QToolButton* button_brush;
    QToolButton* button_eraser;

    void AddTool(const QString& name, const QString& icon_path, const QString& tool_tip, int tool_id);

    QVBoxLayout* main_layout;
    QButtonGroup* buttonGroup;

    QVector<CToolButton*> tool_buttons;
};

#endif // TOOL_PANEL_H
