#ifndef QTSINK_H
#define QTSINK_H

#include "logging/log.h"
#include "logging/sink.h"
#include <qobject.h>
#include <qtmetamacros.h>

class CLogRelay : public QObject
{
    Q_OBJECT

signals:
    void MessageLogged(int level, const QString& message);
};

class CQtSink : public ILogSink
{
public:
    virtual bool IsValid() const override;
    virtual void Log(const ELogLevel level, const char* message) override;

    CLogRelay& GetRelay()
    {
        return relay;
    }

private:
    CLogRelay relay;
};

#endif // QTSINK_H
