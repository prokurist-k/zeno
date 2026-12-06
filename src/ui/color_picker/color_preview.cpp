#include "color_preview.h"
#include <qpainter.h>

CColorPreview::CColorPreview(QWidget* parent)
    : QWidget(parent)
{
}

void CColorPreview::SetColor(const QColor& color)
{
    preview_color = color;
    update();
}

void CColorPreview::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event)

    QPainter p(this);
    DrawCheckerboard(p, rect());
    p.fillRect(rect(), preview_color);
}

void CColorPreview::DrawCheckerboard(QPainter& painter, const QRect& target_rect) const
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
