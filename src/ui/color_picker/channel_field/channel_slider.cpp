#include "channel_slider.h"
#include <QMouseEvent>
#include <QtGlobal>
#include <qpainter.h>

CChannelSlider::CChannelSlider(int max_value, QWidget* parent)
    : QWidget(parent)
{
    setFixedHeight(6);
}

int CChannelSlider::GetValue() const
{
    return value;
}

void CChannelSlider::SetValue(int v)
{
    v = qBound(0, v, max);
    if (value == v)
    {
        return;
    }
    value = v;
    update();
    emit OnValueChanged(value);
}

void CChannelSlider::SetGradient(const QColor& from, const QColor& to)
{
    SetGradient(QGradientStops { { 0.0, from }, { 1.0, to } });
}

void CChannelSlider::SetGradient(const QGradientStops& stops)
{
    gradient_stops = stops;
    update();
}

void CChannelSlider::paintEvent(QPaintEvent* e)
{
    Q_UNUSED(e)
    QPainter p(this);

    QLinearGradient grad(0, 0, width(), 0);
    grad.setStops(gradient_stops);
    p.fillRect(rect(), grad);

    int x = value * (width() - 1) / max;
    p.setPen(Qt::black);
    p.drawLine(x - 1, 0, x - 1, height() - 1);
    p.setPen(Qt::white);
    p.drawLine(x, 0, x, height() - 1);
}

void CChannelSlider::mousePressEvent(QMouseEvent* e)
{
    SetValue(ValueFromX(e->pos().x()));
}

void CChannelSlider::mouseMoveEvent(QMouseEvent* e)
{
    SetValue(ValueFromX(e->pos().x()));
}

int CChannelSlider::ValueFromX(int x) const
{
    if (width() <= 1)
    {
        return 0;
    }

    // x = hue * (width() - 1) / max
    //  max*x = hue * (witdh() - 1)
    //  hue = max * x/(width()-1)
    const int result = (max * x) / (width() - 1);
    return qBound(0, result, max);
}
