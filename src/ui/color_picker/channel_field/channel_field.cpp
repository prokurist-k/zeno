#include "channel_field.h"
#include "channel_slider.h"
#include "channel_spin_box.h"
#include <QVBoxLayout>

CChannelField::CChannelField(int max_value, QWidget* parent)
    : QWidget(parent)
{
    spin_box = new CChannelSpinBox(max_value);
    slider = new CChannelSlider(max_value);

    auto* layout = new QVBoxLayout();
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(spin_box);
    layout->addWidget(slider);
    setLayout(layout);

    connect(spin_box, &QSpinBox::valueChanged, this, [this](int v)
        { slider->SetValue(v); });

    connect(slider, &CChannelSlider::OnValueChanged, this, [this](int v)
        {
        QSignalBlocker block(spin_box);
        spin_box->setValue(v); });

    connect(slider, &CChannelSlider::OnValueChanged, this, &CChannelField::OnValueChanged);
}

void CChannelField::SetValue(int v)
{
    QSignalBlocker block_spin(spin_box);
    QSignalBlocker block_slider(slider);
    spin_box->setValue(v);
    slider->SetValue(v);
}

void CChannelField::SetGradient(const QColor& from, const QColor& to)
{
    slider->SetGradient(from, to);
}

void CChannelField::SetGradient(const QGradientStops& stops)
{
    slider->SetGradient(stops);
}
