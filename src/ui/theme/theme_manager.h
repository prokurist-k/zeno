#ifndef THEME_MAANGER_H
#define THEME_MAANGER_H

enum class ETheme
{
    Dark,
    Light
};

inline const char* ToString(ETheme t)
{
    switch (t)
    {
    case ETheme::Dark:
        return "dark";
    case ETheme::Light:
        return "light";
    default:
        return "[Unknown ETheme]";
    }
}

class CThemeManager
{
public:
    CThemeManager();

    bool SetTheme(const ETheme new_theme);
    ETheme GetTheme() const;

private:
    ETheme current_theme = ETheme::Light;
};

#endif // THEME_MAANGER_H
