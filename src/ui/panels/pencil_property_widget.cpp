#include "panels/pencil_property_widget.h"
#include "pencil_property_widget.h"
#include <QBoxLayout>
#include <QComboBox>
#include <QGridLayout>
#include <QLabel>
#include <QSlider>
#include <QSpinBox>

CPencilPropertyWidget::CPencilPropertyWidget(SToolSettings& settings, QWidget* parent)
    : QWidget(parent)
    , tool_settings(settings)
{
    QVBoxLayout* main_layout = new QVBoxLayout();
    QLabel* label = new QLabel("Pencil Properties");
    main_layout->addWidget(label);

    QGridLayout* properties_layout = new QGridLayout();
    properties_layout->setColumnStretch(0, 1);
    properties_layout->setColumnStretch(1, 1);
    properties_layout->addWidget(new QLabel("Size:"), 0, 0);
    properties_layout->addWidget(new QLabel("Shape:"), 1, 0);

    QHBoxLayout* size_slider_layout = new QHBoxLayout();
    size_slider = new QSlider(Qt::Horizontal, this);
    size_slider->setRange(1, 64);
    size_slider->setValue(static_cast<int>(tool_settings.pencil_size));
    size_slider_layout->addWidget(size_slider);

    size_spin_box = new QSpinBox();
    size_spin_box->setRange(1, 64);
    size_spin_box->setValue(static_cast<int>(tool_settings.pencil_size));
    size_slider_layout->addWidget(size_spin_box);

    properties_layout->addLayout(size_slider_layout, 0, 1);

    shape_combo_box = new QComboBox();
    shape_combo_box->addItem("Square", static_cast<int32_t>(EPencilShape::square));
    shape_combo_box->addItem("Circle", static_cast<int32_t>(EPencilShape::circle));

    properties_layout->addWidget(shape_combo_box, 1, 1);

    main_layout->addLayout(properties_layout);

    connect(size_slider, &QSlider::valueChanged, this, [this](int value)
        {
            tool_settings.pencil_size = static_cast<uint32_t>(value);;
            QSignalBlocker blocker(size_spin_box);
            size_spin_box->setValue(value); });

    connect(size_spin_box, &QSpinBox::valueChanged, this, [this](int value)
        { tool_settings.pencil_size = static_cast<uint32_t>(value);
            QSignalBlocker blocker(size_slider);
            size_slider->setValue(value); });

    connect(shape_combo_box, &QComboBox::currentIndexChanged, this, [this]()
        { tool_settings.pencile_shape = static_cast<EPencilShape>(shape_combo_box->currentData().toInt()); });

    setLayout(main_layout);
}
