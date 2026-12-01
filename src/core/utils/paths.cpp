#include "../platform/platform_utils.h"
#include "paths.h"
#include <filesystem>

std::string CPaths::root_directory;
std::string CPaths::application_directory;

bool CPaths::Initialize()
{
    const std::string executable_path = CPlatformUtils::GetExecutablePath();

    std::filesystem::path current_path = std::filesystem::path(executable_path).parent_path();

    const std::string application_dir_name = "zeno";

    while (current_path.has_parent_path() && current_path.parent_path() != current_path)
    {
        bool application_dir_found = std::filesystem::is_directory(current_path / application_dir_name);
        if (application_dir_found)
        {
            root_directory = current_path.string();
            break;
        }

        current_path = current_path.parent_path();
    }

    if (root_directory.empty())
    {
        root_directory = "";
        return false;
    }

    std::filesystem::path root_path(root_directory);
    root_directory = root_path.lexically_normal().string();

    application_directory = (std::filesystem::path(root_directory) / application_dir_name).string();
    return true;
}

std::string CPaths::RootDir()
{
    return root_directory;
}

std::string CPaths::ApplicationDir()
{
    return application_directory;
}

std::string CPaths::SavedDir()
{
    const std::string saved_folder_name = "saved";
    return (std::filesystem::path(application_directory) / saved_folder_name).string();
}

std::string CPaths::LogDir()
{
    const std::string log_folder_name = "logs";
    return (std::filesystem::path(SavedDir()) / log_folder_name).string();
}
