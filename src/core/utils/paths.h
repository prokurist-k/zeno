#ifndef PATHS_H
#define PATHS_H

#include <string>

class CPaths
{
public:
    static bool Initialize();

    static std::string RootDir();
    static std::string ApplicationDir();
    static std::string LogDir();
    static std::string SavedDir();

private:
    static std::string root_directory;
    static std::string application_directory;
};

#endif // PATHS_H
