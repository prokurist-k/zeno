#include "color_picker.h"
#include <QPainter>
#include <qbrush.h>
#include <qevent.h>
#include <qglobal.h>
#include <qpoint.h>

CHueSlider::CHueSlider(QWidget* parent)
    : QWidget(parent)
{
}

int CHueSlider::GetHue() const
{
    return hue;
}

void CHueSlider::SetHue(const int h)
{
    if (hue == h)
    {
        return;
    }

    hue = h;
    update();
    emit OnHueChanged(hue);
}

void CHueSlider::paintEvent(QPaintEvent* paint_event)
{
    Q_UNUSED(paint_event);

    QPainter p(this);

    QLinearGradient grad(0, 0, width(), 0);
    for (int i = 0; i <= 6; ++i)
    {
        grad.setColorAt(i / 6.0, QColor::fromHsv(i * 60 % 360, 255, 255));
    }

    p.fillRect(rect(), grad);

    int x = hue * (width() - 1) / 359;
    p.setPen(Qt::white);
    p.drawLine(x, 0, x, height() - 1);
}
