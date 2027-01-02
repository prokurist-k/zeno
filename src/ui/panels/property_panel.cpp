#include "color_picker/color_picker.h"
#include "editor.h"
#include "eraser_property_widget.h"
#include "pencil_property_widget.h"
#include "property_panel.h"
#include <QStackedWidget>
#include <QVBoxLayout>
#include <qcolordialog.h>

CPropertyPanel::CPropertyPanel(QWidget* parent)
    : QWidget(parent)
{
    main_layout = new QVBoxLayout(this);
    main_layout->addWidget(new CColorPicker(this), 0);

    tool_property_map.emplace(-1, new QWidget(this));
    tool_property_map.emplace(0, new CPencilPropertyWidget(CEditor::Get().GetToolSettings(), this));
    tool_property_map.emplace(1, new CEraserPropertyWidget(CEditor::Get().GetToolSettings(), this));

    stacked_widget = new QStackedWidget();
    for (const auto& e : tool_property_map)
    {
        stacked_widget->addWidget(e.second);
    }

    main_layout->addWidget(stacked_widget, 0);
    main_layout->addStretch(1);
}

void CPropertyPanel::SwitchPropertyToolPanel(int id)
{
    auto it = tool_property_map.find(id);
    if (it != tool_property_map.end())
    {
        stacked_widget->setCurrentWidget(it->second);
    }
}
