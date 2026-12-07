#ifndef COLOR_PICKER_H
#define COLOR_PICKER_H

#include <QBoxLayout>
#include <QWidget>
#include <qtmetamacros.h>

class CChannelSpinBox;
class CColorPreview;
class CChannelField;

class CColorPicker : public QWidget
{
public:
    CColorPicker(QWidget* parent = nullptr);

private:
    QWidget* CreateColorArea();
    QWidget* CreateAdvancedArea();
    QWidget* CreateButtonArea();

    void SetHsva(int h, int s, int v, int a);
    void SetRgba(int r, int g, int b, int a);
    void UpdateBoxes();
    void UpdateGradients();

private:
    CChannelField* channel_field_r = nullptr;
    CChannelField* channel_field_g = nullptr;
    CChannelField* channel_field_b = nullptr;
    CChannelField* channel_field_a = nullptr;

    CChannelField* channel_field_h = nullptr;
    CChannelField* channel_field_s = nullptr;
    CChannelField* channel_field_v = nullptr;

    CColorPreview* old_color_preview = nullptr;
    CColorPreview* new_color_preview = nullptr;

    int hue = 0;
    int sat = 0;
    int val = 255;
    int alpha = 255;

    QColor color = QColor::fromHsv(0, 0, 255, 255);
};

#endif // COLOR_PICKER_H
