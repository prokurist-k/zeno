#ifndef CHANNEL_SLIDER_H
#define CHANNEL_SLIDER_H

#include <QWidget>
#include <qbrush.h>

class CChannelSlider : public QWidget
{
    Q_OBJECT
public:
    explicit CChannelSlider(int max_value, QWidget* parent = nullptr);

    int GetValue() const;
    void SetValue(int v);
    void SetGradient(const QColor& from, const QColor& to);
    void SetGradient(const QGradientStops& stops);

signals:
    void OnValueChanged(int value);

protected:
    virtual void paintEvent(QPaintEvent* e) override;
    virtual void mousePressEvent(QMouseEvent* e) override;
    virtual void mouseMoveEvent(QMouseEvent* e) override;

private:
    int ValueFromX(int x) const;

    int max = 255;
    int value = 0;
    QColor color_from = Qt::black;
    QColor color_to = Qt::white;
    QGradientStops gradient_stops;
};

#endif // CHANNEL_SLIDER_H
