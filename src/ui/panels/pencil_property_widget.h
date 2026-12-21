#ifndef PENCIL_PROPERTY_WIDGET_H
#define PENCIL_PROPERTY_WIDGET_H

#include "tools/tool.h"
#include <QWidget>

class QSpinBox;
class QComboBox;

class QSlider;

class CPencilPropertyWidget : public QWidget
{
public:
    explicit CPencilPropertyWidget(SToolSettings& settings, QWidget* parent = nullptr);

private:
    QSlider* size_slider;
    QSpinBox* size_spin_box;
    QComboBox* shape_combo_box;

    SToolSettings& tool_settings;
};

#endif // PENCIL_PROPERTY_WIDGET_H
