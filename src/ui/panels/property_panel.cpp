#include "color_picker/color_picker.h"
#include "editor.h"
#include "pencil_property_widget.h"
#include "property_panel.h"
#include <QVBoxLayout>
#include <qcolordialog.h>

CPropertyPanel::CPropertyPanel(QWidget* parent)
    : QWidget(parent)
{
    main_layout = new QVBoxLayout(this);
    main_layout->addWidget(new CColorPicker(this), 0);
    main_layout->addWidget(new CPencilPropertyWidget(CEditor::Get().GetToolSettings(), this), 0);
    main_layout->addStretch(1);
}
