#ifndef CHANNEL_SPIN_BOX_H
#define CHANNEL_SPIN_BOX_H

#include <qspinbox.h>
class CChannelSpinBox : public QSpinBox
{
public:
    explicit CChannelSpinBox(int max_value, QWidget* parent = nullptr);
};

#endif // CHANNEL_SPIN_BOX_H
