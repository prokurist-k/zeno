#include "color_picker/color_picker.h"
#include "property_panel.h"
#include <QVBoxLayout>
#include <qcolordialog.h>

CPropertyPanel::CPropertyPanel(QWidget* parent)
    : QWidget(parent)
{
    main_layout = new QVBoxLayout(this);

    main_layout->setContentsMargins(4, 4, 4, 4);
    main_layout->setSpacing(4);

    main_layout->addWidget(new CHueSlider(this), 0);
}
