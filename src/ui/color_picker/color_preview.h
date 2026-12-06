#ifndef COLOR_PREVIEW_H
#define COLOR_PREVIEW_H

#include <QColor>
#include <QWidget>

class CColorPreview : public QWidget
{
public:
    explicit CColorPreview(QWidget* parent = nullptr);
    void SetColor(const QColor& color);

protected:
    virtual void paintEvent(QPaintEvent* event) override;

private:
    void DrawCheckerboard(QPainter& painter, const QRect& target_rect) const;

private:
    QColor preview_color = QColor(0, 0, 0, 0);
};

#endif // COLOR_PREVIEW_H
