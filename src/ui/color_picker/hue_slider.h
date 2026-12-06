#ifndef HUE_SLIDER_H
#define HUE_SLIDER_H

#include <QWidget>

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

#endif // HUE_SLIDER_H
