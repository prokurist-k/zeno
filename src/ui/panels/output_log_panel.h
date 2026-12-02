#ifndef OUTPUT_LOG_PANEL_H
#define OUTPUT_LOG_PANEL_H

#include "logging/log.h"
#include <QPlainTextEdit>

class COutputLogPanel : public QPlainTextEdit
{
public:
    explicit COutputLogPanel(QWidget* parent = nullptr);
    void AddLogMessage(ELogLevel log_level, std::string message);
};

#endif // OUTPUT_LOG_PANEL_H
