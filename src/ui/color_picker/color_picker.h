#ifndef COLOR_PICKER_H
#define COLOR_PICKER_H

#include <qtmetamacros.h>
#include <qwidget.h>

class QPaintEvent;

class CHueSlider : public QWidget
{
    Q_OBJECT

public:
    CHueSlider(QWidget* parent = nullptr);

    int GetHue() const;
    void SetHue(const int h);

signals:
    void OnHueChanged(int h);

protected:
    virtual void paintEvent(QPaintEvent* paint_event) override;

private:
    int hue = 0;
};

#endif // COLOR_PICKER_H
