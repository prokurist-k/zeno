#include "output_log_panel.h"
#include <qobject.h>

COutputLogPanel::COutputLogPanel(QWidget* parent)
    : QPlainTextEdit(parent)
{
    setReadOnly(true);
    setAcceptDrops(false);
    setMaximumBlockCount(5000);
}

void COutputLogPanel::AddLogMessage(ELogLevel log_level, std::string message)
{
    QString m = QString::fromStdString(message);
    appendPlainText(m);
}
