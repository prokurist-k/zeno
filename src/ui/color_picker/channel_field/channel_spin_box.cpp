#include "channel_spin_box.h"

CChannelSpinBox::CChannelSpinBox(int max_value, QWidget* parent)
    : QSpinBox(parent)
{
    setRange(0, max_value);
    setFixedHeight(25);
    setButtonSymbols(QAbstractSpinBox::NoButtons);
    setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    setStyleSheet("background: #333;");
    setKeyboardTracking(false);
}
