#include "tool_panel.h"
#include <QButtonGroup>
#include <QVBoxLayout>
#include <qglobal.h>
#include <qnamespace.h>

CToolButton::CToolButton(const QString& tool_name, const QIcon& tool_icon, const QString& tool_tip, QWidget* parent)
    : QToolButton(parent)
{
    setIcon(tool_icon);
    setText(tool_name);

    setCheckable(true);
    setAutoRaise(true);

    setIconSize(QSize(48, 48));
    setFixedSize(48, 48);

    setToolTip(tool_tip);
    setToolButtonStyle(Qt::ToolButtonIconOnly);
}

CToolPanel::CToolPanel(QWidget* parent)
    : QWidget(parent)
{
    main_layout = new QVBoxLayout(this);

    main_layout->setContentsMargins(0, 20, 0, 0);
    main_layout->setSpacing(4);

    button_group = new QButtonGroup(this);
    button_group->setExclusive(false);

    AddTool("Pencil", ":/toolbar/pencil.svg", "", 0);
    AddTool("Eraser", ":/toolbar/eraser.svg", "", 1);
    AddTool("Fill", ":/toolbar/paintbucket.svg", "", 2);
    AddTool("Eyedropper", ":/toolbar/pipette.svg", "", 3);
    AddTool("Selection", ":/toolbar/selection.svg", "", 4);
    AddTool("Move", ":/toolbar/move.svg", "", 5);

    main_layout->addStretch();

    if (!tool_buttons.isEmpty())
    {
        tool_buttons[0]->setChecked(true);
    }

    setFixedWidth(48);
}

void CToolPanel::SetActiveTool(int tool_id)
{
    QAbstractButton* target = button_group->button(tool_id);
    for (QAbstractButton* b : button_group->buttons())
    {
        b->setChecked(b == target);
    }
}

void CToolPanel::AddTool(const QString& name, const QString& icon_path, const QString& tool_tip, int tool_id)
{
    CToolButton* button = new CToolButton(name, QIcon(icon_path), tool_tip, this);

    button_group->addButton(button, tool_id);
    main_layout->addWidget(button, 0, Qt::AlignTop);
    tool_buttons.append(button);

    connect(button, &QToolButton::clicked, this,
        [this, button, tool_id]()
        {
            if (button->isChecked())
            {
                for (auto& b : button_group->buttons())
                {
                    if (button == b)
                        continue;
                    b->setChecked(b == button);
                }
                emit ToolSelected(tool_id);
            }
            else
            {
                emit ToolSelected(-1);
            }
        });
}
