#ifndef PLACEHOLDER_WIDGET_H
#define PLACEHOLDER_WIDGET_H

#include <QColor>
#include <QString>
#include <QWidget>

class CPlaceholderWidget : public QWidget
{
public:
    CPlaceholderWidget(const QString& in_text, const QColor& in_color, QWidget* parent = nullptr);

    void SetSquare(bool square);
    int heightForWidth(int w) const override;

protected:
    void paintEvent(QPaintEvent* paint_event) override;

private:
    QString text;
    QColor color;
    bool is_square = false;
};

#endif // PLACEHOLDER_WIDGET_H
