#ifndef CANVASWIDGET_H
#define CANVASWIDGET_H

#include "documents/document.h"
#include "math/point.h"
#include <QPoint>
#include <QSize>
#include <QWidget>
#include <optional>

class CCanvasWidget : public QWidget
{
    Q_OBJECT
public:
    CCanvasWidget(CDocument& doc, QWidget* parent = nullptr);

    virtual QSize sizeHint() const override;

    CDocument& GetDocument() const
    {
        return document;
    }

protected:
    virtual void mouseReleaseEvent(QMouseEvent* event) override;
    virtual void mousePressEvent(QMouseEvent* event) override;
    virtual void mouseMoveEvent(QMouseEvent* event) override;
    virtual void wheelEvent(QWheelEvent* event) override;
    virtual void paintEvent(QPaintEvent* event) override;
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

    CDocument& document;
};

#endif // CANVASWIDGET_H
