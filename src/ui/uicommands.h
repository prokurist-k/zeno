#ifndef UICOMMANDS_H
#define UICOMMANDS_H

#include <functional>
#include <string>
#include <unordered_map>

class CUICommandInfo
{
public:
    CUICommandInfo(const CUICommandInfo&) = delete;
    CUICommandInfo& operator=(const CUICommandInfo&) = delete;

    CUICommandInfo(std::string in_id, std::string in_label, std::string in_tooltip, std::string in_shortcut)
        : id(std::move(in_id))
        , label(std::move(in_label))
        , tooltip(std::move(in_tooltip))
        , shortcut(std::move(in_shortcut))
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

private:
    std::string id;
    std::string label;
    std::string tooltip;
    std::string shortcut;
};

class CUICommandRegistry
{
public:
    const CUICommandInfo& RegisterCommand(std::string command_id, std::string in_label, std::string in_tooltip, std::string in_shortcut);
    const CUICommandInfo* GetCommand(const std::string& id) const;

private:
    std::unordered_map<std::string, CUICommandInfo> commands;
};

struct SUICommandBinding
{
    SUICommandBinding(std::function<void()> in_exec, std::function<bool()> in_can_exec)
        : exec(std::move(in_exec))
        , can_exec(std::move(in_can_exec))
    {
    }
    std::function<void()> exec;
    std::function<bool()> can_exec;
};

class CUICommandList
{
public:
    void Map(const CUICommandInfo& command_info, std::function<void()> command_execute, std::function<bool()> command_can_execute = []
        { return true; });
    bool Execute(const CUICommandInfo& command_info) const;
    bool CanExecute(const CUICommandInfo& command_info) const;

private:
    bool IsExecutable(const SUICommandBinding& b) const;

private:
    std::unordered_map<const CUICommandInfo*, SUICommandBinding> command_bindings;
};

#endif // UICOMMANDS_H
