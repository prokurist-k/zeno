#include "logging/log.h"
#include "uicommands.h"

#include <cassert>
#include <utility>

const CUICommandInfo& CUICommandRegistry::RegisterCommand(std::string command_id, std::string in_label, std::string in_tooltip, std::string in_shortcut, CUICommandInfo::EType type)
{
    [[maybe_unused]] auto [it, inserted] = commands.try_emplace(command_id, std::move(command_id), std::move(in_label), std::move(in_tooltip), std::move(in_shortcut), type);
    assert(inserted && "Command already exist");
    return it->second;
}

const CUICommandInfo* CUICommandRegistry::GetCommand(const std::string& id) const
{
    auto it = commands.find(id);
    return it != commands.end() ? &it->second : nullptr;
}

void CUICommandList::Map(const CUICommandInfo& command_info, std::function<void()> command_execute, std::function<bool()> command_can_execute /* = []{ return true; }*/, std::function<bool()> is_checked /* = []{ return false; }*/)
{
    assert(command_execute && "No valid execute provided");
    [[maybe_unused]] auto [it, inserted] = command_bindings.try_emplace(&command_info, std::move(command_execute), std::move(command_can_execute), std::move(is_checked));
    assert(inserted && "Command binding already exist");
}

bool CUICommandList::Execute(const CUICommandInfo& command_info) const
{
    auto it = command_bindings.find(&command_info);
    if (it == command_bindings.end())
    {
        ZENO_LOG(Warning, "No binding found for UI command %s.", command_info.GetId().c_str())
        return false;
    }
    if (!IsExecutable(it->second))
    {
        ZENO_LOG(Log, "UI command %s is not executable.", command_info.GetId().c_str())
        return false;
    }

    it->second.exec();
    return true;
}

bool CUICommandList::CanExecute(const CUICommandInfo& command_info) const
{
    auto it = command_bindings.find(&command_info);
    return it != command_bindings.end() && IsExecutable(it->second);
}

bool CUICommandList::IsExecutable(const SUICommandBinding& b) const
{
    return b.exec && (!b.can_exec || b.can_exec());
}

bool CUICommandList::IsChecked(const CUICommandInfo& command_info) const
{
    auto it = command_bindings.find(&command_info);
    return it != command_bindings.end() && it->second.is_checked();
}
