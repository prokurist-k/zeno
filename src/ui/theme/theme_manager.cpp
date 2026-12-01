#include "logging/log.h"
#include "theme_manager.h"
#include <qapplication.h>
#include <qbytearray.h>
#include <qfile.h>
#include <qiodevicebase.h>
#include <qobject.h>

CThemeManager::CThemeManager()
{
}

bool CThemeManager::SetTheme(const ETheme new_theme)
{
    if (current_theme == new_theme)
    {
        ZENO_LOG(Log, "Requested theme is already active.")
        return false;
    }

    QString theme_resource;
    switch (new_theme)
    {
    case ETheme::Dark:
        theme_resource = ":/themes/dark.qss";
        break;
    case ETheme::Light:
        theme_resource = ":/themes/light.qss";
        break;
    default:
        ZENO_LOG(Warning, "Cannot set theme: unsupported theme value '%s'.", ToString(new_theme))
        return false;
    }

    QFile theme(theme_resource);
    if (theme.open(QIODeviceBase::ReadOnly))
    {
        QString theme_sheet = QString::fromUtf8(theme.readAll());
        qApp->setStyleSheet(theme_sheet);

        current_theme = new_theme;
        ZENO_LOG(Log, "'%s' theme successfully loaded.", ToString(current_theme));
        return true;
    }

    ZENO_LOG(Error, "Failed to open theme resource '%s'.", theme_resource.toStdString().c_str());
    return false;
}

ETheme CThemeManager::GetTheme() const
{
    return current_theme;
}
