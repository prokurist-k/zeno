#include "channel_field/channel_field.h"
#include "color_picker.h"
#include "color_picker/color_preview.h"
#include "editor.h"
#include "math/color.h"
#include <QLabel>
#include <QMessageBox>
#include <QVBoxLayout>
#include <qboxlayout.h>
#include <qcolor.h>
#include <qframe.h>
#include <qgridlayout.h>
#include <qlabel.h>
#include <qmessagebox.h>
#include <qobject.h>

CColorPicker::CColorPicker(QWidget* parent)
    : QWidget(parent)
{
    QVBoxLayout* main_layout = new QVBoxLayout();

    main_layout->addWidget(CreateColorArea());
    main_layout->addWidget(CreateAdvancedArea());
    main_layout->addWidget(CreateButtonArea());

    SetHsva(0, 0, 0, 255);

    old_color_preview->SetColor(color);

    connect(channel_field_r, &CChannelField::OnValueChanged, this, [this](int value)
        { SetRgba(value, color.green(), color.blue(), color.alpha()); });

    connect(channel_field_g, &CChannelField::OnValueChanged, this, [this](int value)
        { SetRgba(color.red(), value, color.blue(), color.alpha()); });

    connect(channel_field_b, &CChannelField::OnValueChanged, this, [this](int value)
        { SetRgba(color.red(), color.green(), value, color.alpha()); });

    connect(channel_field_a, &CChannelField::OnValueChanged, this, [this](int value)
        { SetRgba(color.red(), color.green(), color.blue(), value); });

    connect(channel_field_h, &CChannelField::OnValueChanged, this, [this](int value)
        { SetHsva(value, sat, val, alpha); });

    connect(channel_field_s, &CChannelField::OnValueChanged, this, [this](int value)
        { SetHsva(hue, value, val, alpha); });

    connect(channel_field_v, &CChannelField::OnValueChanged, this, [this](int value)
        { SetHsva(hue, sat, value, alpha); });

    setLayout(main_layout);
}

QWidget* CColorPicker::CreateColorArea()
{
    QFrame* color_area = new QFrame();
    color_area->setStyleSheet("background: #444;");
    color_area->setMinimumSize(300, 300);

    QHBoxLayout* color_area_layout = new QHBoxLayout();

    QFrame* wheel_placeholder = new QFrame();
    wheel_placeholder->setStyleSheet("background: #555;");
    wheel_placeholder->setMinimumSize(300, 300);
    color_area_layout->addWidget(wheel_placeholder);

    QFrame* slider1_placeholder = new QFrame();
    slider1_placeholder->setStyleSheet("background: #555;");
    slider1_placeholder->setFixedWidth(25);
    color_area_layout->addWidget(slider1_placeholder);

    QFrame* slider2_placeholder = new QFrame();
    slider2_placeholder->setStyleSheet("background: #555;");
    slider2_placeholder->setFixedWidth(25);
    color_area_layout->addWidget(slider2_placeholder);

    QVBoxLayout* color_layout = new QVBoxLayout();
    old_color_preview = new CColorPreview();
    old_color_preview->setMinimumSize(100, 50);
    new_color_preview = new CColorPreview();
    new_color_preview->setMinimumSize(100, 50);
    color_layout->addWidget(old_color_preview);
    color_layout->addWidget(new_color_preview);
    color_area_layout->addLayout(color_layout);

    color_area->setLayout(color_area_layout);
    return color_area;
}

QWidget* CColorPicker::CreateAdvancedArea()
{
    QFrame* advanced_area = new QFrame();
    advanced_area->setStyleSheet("background: #745;");
    advanced_area->setMinimumSize(300, 300);

    QHBoxLayout* h_layout = new QHBoxLayout();
    QGridLayout* grid_left = new QGridLayout();
    grid_left->addWidget(new QLabel("R"), 0, 0);
    channel_field_r = new CChannelField(255);
    grid_left->addWidget(channel_field_r, 0, 1);

    grid_left->addWidget(new QLabel("G"), 1, 0);
    channel_field_g = new CChannelField(255);
    grid_left->addWidget(channel_field_g, 1, 1);

    grid_left->addWidget(new QLabel("B"), 2, 0);
    channel_field_b = new CChannelField(255);
    grid_left->addWidget(channel_field_b, 2, 1);

    grid_left->addWidget(new QLabel("A"), 3, 0);
    channel_field_a = new CChannelField(255);
    grid_left->addWidget(channel_field_a, 3, 1);

    grid_left->setColumnStretch(0, 0);
    grid_left->setColumnStretch(1, 1);
    grid_left->setRowStretch(4, 1);

    h_layout->addLayout(grid_left, 1);

    QGridLayout* grid_right = new QGridLayout();

    grid_right->addWidget(new QLabel("H"), 0, 0);
    channel_field_h = new CChannelField(359);
    grid_right->addWidget(channel_field_h, 0, 1);

    grid_right->addWidget(new QLabel("S"), 1, 0);
    channel_field_s = new CChannelField(255);
    grid_right->addWidget(channel_field_s, 1, 1);

    grid_right->addWidget(new QLabel("V"), 2, 0);
    channel_field_v = new CChannelField(255);
    grid_right->addWidget(channel_field_v, 2, 1);

    grid_right->setColumnStretch(0, 0);
    grid_right->setColumnStretch(1, 1);
    grid_right->setRowStretch(4, 1);

    h_layout->addLayout(grid_right, 1);

    advanced_area->setLayout(h_layout);
    return advanced_area;
}

QWidget* CColorPicker::CreateButtonArea()
{
    QFrame* button_area = new QFrame();
    button_area->setStyleSheet("background: #222;");
    button_area->setMinimumSize(300, 40);
    return button_area;
}

void CColorPicker::SetHsva(int h, int s, int v, int a)
{
    hue = h;
    sat = s;
    val = v;
    alpha = a;
    color = QColor::fromHsv(hue, sat, val, alpha);
    CEditor::Get().GetToolSettings().stroke_color = SColor(color.red(), color.green(), color.blue(), color.alpha());
    UpdateBoxes();
    new_color_preview->SetColor(color);
}

void CColorPicker::SetRgba(int r, int g, int b, int a)
{
    QColor c = QColor::fromRgb(r, g, b, a);

    int new_hue = c.hsvHue();
    if (new_hue < 0)
    {
        new_hue = hue;
    }

    SetHsva(new_hue, c.hsvSaturation(), c.value(), a);
}

void CColorPicker::UpdateBoxes()
{
    QSignalBlocker block_r(channel_field_r);
    QSignalBlocker block_g(channel_field_g);
    QSignalBlocker block_b(channel_field_b);
    QSignalBlocker block_a(channel_field_a);

    QSignalBlocker block_h(channel_field_h);
    QSignalBlocker block_s(channel_field_s);
    QSignalBlocker block_v(channel_field_v);

    channel_field_r->SetValue(color.red());
    channel_field_g->SetValue(color.green());
    channel_field_b->SetValue(color.blue());
    channel_field_a->SetValue(color.alpha());

    channel_field_h->SetValue(color.hsvHue());
    channel_field_s->SetValue(color.hsvSaturation());
    channel_field_v->SetValue(color.value());

    UpdateGradients();
}

void CColorPicker::UpdateGradients()
{
    channel_field_r->SetGradient(QColor(0, color.green(), color.blue()), QColor(255, color.green(), color.blue()));
    channel_field_g->SetGradient(QColor(color.red(), 0, color.blue()), QColor(color.red(), 255, color.blue()));
    channel_field_b->SetGradient(QColor(color.red(), color.green(), 0), QColor(color.red(), color.green(), 255));
    channel_field_a->SetGradient(QColor(color.red(), color.green(), color.blue(), 0), QColor(color.red(), color.green(), color.blue(), 255));

    QGradientStops hue_stops;
    for (int i = 0; i <= 6; ++i)
    {
        hue_stops.append({ i / 6.0, QColor::fromHsv(i * 60 % 360, sat, val) });
    }
    channel_field_h->SetGradient(hue_stops);
    // channel_field_h->SetGradient(QColor::fromHsv(0, sat, val), QColor::fromHsv(359, sat, val));
    channel_field_s->SetGradient(QColor::fromHsv(hue, 0, val), QColor::fromHsv(hue, 255, val));
    channel_field_v->SetGradient(QColor::fromHsv(hue, sat, 0), QColor::fromHsv(hue, sat, 255));
}
