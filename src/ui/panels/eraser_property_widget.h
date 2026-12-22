#ifndef ERASER_PROPERTY_WIDGET_H
#define ERASER_PROPERTY_WIDGET_H

#include "tools/tool.h"
#include <QWidget>

class QSpinBox;
class QComboBox;

class QSlider;

class CEraserPropertyWidget : public QWidget
{
public:
    explicit CEraserPropertyWidget(SToolSettings& settings, QWidget* parent = nullptr);

private:
    QSlider* size_slider;
    QSpinBox* size_spin_box;

    SToolSettings& tool_settings;
};

#endif // ERASER_PROPERTY_WIDGET_H
