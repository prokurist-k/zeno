#include "logging/log.h"
#include "qtsink.h"

bool CQtSink::IsValid() const
{
    return true;
}

void CQtSink::Log(const ELogLevel level, const char* message)
{
    emit relay.MessageLogged(static_cast<int>(level), QString::fromUtf8(message));
}
