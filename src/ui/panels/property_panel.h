#ifndef PROPERTY_PANEL_H
#define PROPERTY_PANEL_H

#include <qwidget.h>

class QVBoxLayout;
class QStackedWidget;

class CPropertyPanel : public QWidget
{
public:
    CPropertyPanel(QWidget* parent = nullptr);

    void SwitchPropertyToolPanel(int id);

private:
    QVBoxLayout* main_layout;
    QStackedWidget* stacked_widget;

    std::unordered_map<int, QWidget*> tool_property_map;
};

#endif // PROPERTY_PANEL_H
