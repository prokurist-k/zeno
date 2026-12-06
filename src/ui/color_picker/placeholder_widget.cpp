#include "placeholder_widget.h"
#include <QPainter>
#include <QSizePolicy>

CPlaceholderWidget::CPlaceholderWidget(const QString& in_text, const QColor& in_color, QWidget* parent)
    : QWidget(parent)
    , text(in_text)
    , color(in_color)
{
}

void CPlaceholderWidget::SetSquare(bool square)
{
    is_square = square;

    QSizePolicy policy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    policy.setHeightForWidth(square);
    setSizePolicy(policy);
    updateGeometry();
}

int CPlaceholderWidget::heightForWidth(int w) const
{
    return is_square ? w : QWidget::heightForWidth(w);
}

void CPlaceholderWidget::paintEvent(QPaintEvent* paint_event)
{
    Q_UNUSED(paint_event);

    QPainter p(this);
    p.fillRect(rect(), color);
    p.setPen(Qt::white);
    p.drawText(rect(), Qt::AlignCenter, text);
}
