#ifndef CANVASWIDGET_H
#define CANVASWIDGET_H

#include "math/point.h"
#include "pixelbuffer.h"
#include <optional>
#include <qpoint.h>
#include <qsize.h>
#include <qwidget.h>
#include <qwindowdefs.h>

class CPixelBuffer;

class CCanvasWidget : public QWidget
{
public:
    CCanvasWidget(const CPixelBuffer& pixel_buffer, QWidget* parent = nullptr);

    virtual QSize sizeHint() const override;

protected:
    virtual void mouseReleaseEvent(QMouseEvent* event) override;
    virtual void mousePressEvent(QMouseEvent* event) override;
    virtual void mouseMoveEvent(QMouseEvent* event) override;
    virtual void wheelEvent(QWheelEvent* event) override;
    virtual void paintEvent(QPaintEvent* event) override;
    const CPixelBuffer& buffer;
    double zoom = 16.0;

private:
    void DrawCheckerboard(QPainter& painter, const QRect& target_rect) const;
    std::optional<SPointInt> ScreenToPixel(QPoint screen_pos) const;
    QPointF ScreenToCanvas(QPointF screen_pos) const;
    QSize GetTargetSize() const;
    QPoint GetImageOrigin() const;

    bool is_drawing = false;
    bool panning = false;
    QPoint last_mouse_position;
    QPoint pan_offset;
};

#endif // CANVASWIDGET_H
