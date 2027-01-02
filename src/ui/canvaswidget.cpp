#include "../core/tools/tool.h"
#include "canvaswidget.h"
#include "documents/document.h"
#include "editor.h"
#include "math/color.h"
#include "math/point.h"
#include "pixelbuffer.h"
#include <QMouseEvent>
#include <algorithm>
#include <optional>
#include <qglobal.h>
#include <qimage.h>
#include <qnamespace.h>
#include <qpainter.h>
#include <qpoint.h>
#include <qsize.h>
#include <qwidget.h>

static constexpr double min_zoom = 0.25;
static constexpr double max_zoom = 32.0;

CCanvasWidget::CCanvasWidget(CDocument& doc, QWidget* parent)
    : QWidget(parent)
    , document(doc)
{
    setMouseTracking(true);
}

QSize CCanvasWidget::sizeHint() const
{
    return GetTargetSize();
}

void CCanvasWidget::leaveEvent(QEvent* event)
{
    emit OnCursorPositionChanged(std::nullopt);
    QWidget::leaveEvent(event);
}

void CCanvasWidget::UpdateStatusBarValues()
{
    const int32_t w = document.GetPixelBuffer().GetWidth();
    const int32_t h = document.GetPixelBuffer().GetHeight();
    emit OnSizeChanged(SPointInt(w, h));
    emit OnZoomChanged(zoom);
}

void CCanvasWidget::mouseReleaseEvent(QMouseEvent* event)
{
    if (is_drawing && event->button() == Qt::LeftButton)
    {
        is_drawing = false;
        CEditor::Get().GetCurrentTool().OnRelease(document);
        update();
    }
    else if (event->button() == Qt::MiddleButton)
    {
        panning = false;
    }
}

void CCanvasWidget::mousePressEvent(QMouseEvent* event)
{
    if (!panning && !is_drawing && event->button() == Qt::LeftButton)
    {
        is_drawing = true;
        CEditor::Get().GetCurrentTool().OnPress(document, ScreenToPixel(event->pos()));
        update();
    }
    else if (event->button() == Qt::MiddleButton)
    {
        panning = true;
        last_mouse_position = event->pos();
    }
    else if (is_drawing && event->button() == Qt::RightButton)
    {
        is_drawing = false;
        CEditor::Get().GetCurrentTool().Cancel(document);
        update();
    }
}

void CCanvasWidget::mouseMoveEvent(QMouseEvent* event)
{
    const Qt::MouseButtons buttons = event->buttons();
    const QPoint mouse_position = event->pos();

    emit OnCursorPositionChanged(ScreenToPixel(mouse_position));

    if (!panning && is_drawing && buttons & Qt::LeftButton)
    {
        CEditor::Get().GetCurrentTool().OnMove(document, ScreenToPixel(mouse_position));
        update();
    }

    if (panning)
    {
        const QPoint delta = mouse_position - last_mouse_position;
        pan_offset += delta;
        last_mouse_position = mouse_position;
        update();
    }
}

void CCanvasWidget::wheelEvent(QWheelEvent* event)
{
    if (event->angleDelta().y() > 0)
    {
        zoom *= 1.25;
    }
    else if (event->angleDelta().y() < 0)
    {
        zoom /= 1.25;
    }
    zoom = std::clamp(zoom, min_zoom, max_zoom);

    OnZoomChanged(zoom);

    update();
    event->accept();
}

void CCanvasWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    painter.fillRect(rect(), QColor("#1B1B1F"));

    const CPixelBuffer& buffer = document.GetPixelBuffer();

    const QRect target_rect(GetImageOrigin(), GetTargetSize());
    DrawCheckerboard(painter, target_rect);

    QImage image(reinterpret_cast<const uchar*>(buffer.GetData().data()), buffer.GetWidth(), buffer.GetHeight(), buffer.GetWidth() * static_cast<int>(sizeof(SColor)), QImage::Format_RGBA8888);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, false);
    painter.drawImage(target_rect, image, image.rect());

    painter.setPen(QPen(QColor("#555555"), 1));
    painter.setBrush(Qt::NoBrush);

    const QRectF border_rect(target_rect);
    painter.drawRect(border_rect.adjusted(0.5, 0.5, -0.5, -0.5));
}

void CCanvasWidget::DrawCheckerboard(QPainter& painter, const QRect& target_rect) const
{
    constexpr int tile_size = 16;

    const QColor color_a("#B8B8B8");
    const QColor color_b("#E0E0E0");

    painter.save();
    painter.setClipRect(target_rect);

    for (int row = 0; row < target_rect.height(); row += tile_size)
    {
        for (int col = 0; col < target_rect.width(); col += tile_size)
        {
            const bool alternate = ((row / tile_size) + (col / tile_size)) % 2;
            const QRect tile(target_rect.x() + col, target_rect.y() + row, tile_size, tile_size);

            painter.fillRect(tile, alternate ? color_a : color_b);
        }
    }

    painter.restore();
}

std::optional<SPointInt> CCanvasWidget::ScreenToPixel(QPoint screen_pos) const
{
    int x = screen_pos.x();
    int y = screen_pos.y();

    const QPoint origin = GetImageOrigin();
    x -= origin.x();
    y -= origin.y();

    const QSize target_size = GetTargetSize();

    if (x < 0 || x >= target_size.width() || y < 0 || y >= target_size.height())
    {
        return std::nullopt;
    }

    x /= zoom;
    y /= zoom;

    return SPointInt(x, y);
}

QPointF CCanvasWidget::ScreenToCanvas(QPointF screen_pos) const
{
    const QPoint origin = GetImageOrigin();
    return QPointF((screen_pos.x() - origin.x()) / static_cast<double>(zoom), (screen_pos.y() - origin.y()) / static_cast<double>(zoom));
}

QSize CCanvasWidget::GetTargetSize() const
{
    const CPixelBuffer& buffer = document.GetPixelBufferConst();
    return QSize(buffer.GetWidth() * zoom, buffer.GetHeight() * zoom);
}

QPoint CCanvasWidget::GetImageOrigin() const
{
    const int origin_x = ((width() - GetTargetSize().width()) / 2) + pan_offset.x();
    const int origin_y = ((height() - GetTargetSize().height()) / 2) + pan_offset.y();

    return QPoint(origin_x, origin_y);
}
