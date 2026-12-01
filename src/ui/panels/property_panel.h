#ifndef PROPERTY_PANEL_H
#define PROPERTY_PANEL_H

#include <qwidget.h>

class QVBoxLayout;

class CPropertyPanel : public QWidget
{
public:
    CPropertyPanel(QWidget* parent = nullptr);

private:
    QVBoxLayout* main_layout;
};

#endif // PROPERTY_PANEL_H
