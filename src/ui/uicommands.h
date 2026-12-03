#ifndef UICOMMANDS_H
#define UICOMMANDS_H

#include <functional>
#include <string>
#include <unordered_map>

class CUICommandInfo
{
public:
    enum class EType
    {
        Button,
        Toggle
    };

    CUICommandInfo(const CUICommandInfo&)
        = delete;
    CUICommandInfo& operator=(const CUICommandInfo&) = delete;

    CUICommandInfo(std::string in_id, std::string in_label, std::string in_tooltip, std::string in_shortcut, EType in_type)
        : id(std::move(in_id))
        , label(std::move(in_label))
        , tooltip(std::move(in_tooltip))
        , shortcut(std::move(in_shortcut))
        , type(in_type)
    {
    }

    const std::string& GetId() const
    {
        return id;
    }

    const std::string& GetLabel() const
    {
        return label;
    }

    const std::string& GetTooltip() const
    {
        return tooltip;
    }

    const std::string& GetShortcut() const
    {
        return shortcut;
    }

    EType GetType() const
    {
        return type;
    }

private:
    std::string id;
    std::string label;
    std::string tooltip;
    std::string shortcut;
    EType type;
};

class CUICommandRegistry
{
public:
    const CUICommandInfo& RegisterCommand(std::string command_id, std::string in_label, std::string in_tooltip, std::string in_shortcut, CUICommandInfo::EType type = CUICommandInfo::EType::Button);
    const CUICommandInfo* GetCommand(const std::string& id) const;

private:
    std::unordered_map<std::string, CUICommandInfo> commands;
};

struct SUICommandBinding
{
    SUICommandBinding(std::function<void()> in_exec, std::function<bool()> in_can_exec, std::function<bool()> in_is_checked)
        : exec(std::move(in_exec))
        , can_exec(std::move(in_can_exec))
        , is_checked(std::move(in_is_checked))
    {
    }
    std::function<void()> exec;
    std::function<bool()> can_exec;
    std::function<bool()> is_checked;
};

class CUICommandList
{
public:
    void Map(const CUICommandInfo& command_info, std::function<void()> command_execute, std::function<bool()> command_can_execute = []
        { return true; },
        std::function<bool()> is_checked = []
        { return false; });

    bool Execute(const CUICommandInfo& command_info) const;
    bool CanExecute(const CUICommandInfo& command_info) const;
    bool IsChecked(const CUICommandInfo& command_info) const;

private:
    bool IsExecutable(const SUICommandBinding& b) const;

private:
    std::unordered_map<const CUICommandInfo*, SUICommandBinding> command_bindings;
};

#endif // UICOMMANDS_H
