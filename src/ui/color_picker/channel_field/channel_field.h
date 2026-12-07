#ifndef CHANNEL_FIELD_H
#define CHANNEL_FIELD_H

#include <QWidget>
#include <qbrush.h>

class CChannelSpinBox;
class CChannelSlider;

class CChannelField : public QWidget
{
    Q_OBJECT
public:
    explicit CChannelField(int max_value, QWidget* parent = nullptr);

    void SetValue(int v);
    void SetGradient(const QColor& from, const QColor& to);
    void SetGradient(const QGradientStops& stops);

signals:
    void OnValueChanged(int value);

private:
    CChannelSpinBox* spin_box = nullptr;
    CChannelSlider* slider = nullptr;
};

#endif // CHANNEL_FIELD_H
