#include "../core/logging/log.h"
#include "../core/logging/sink.h"
#include "../core/utils/paths.h"
#include "../ui/editor.h"
#include <QApplication>
#include <iostream>
#include <memory>

int main(int argc, char* argv[])
{
    if (!CPaths::Initialize())
    {
        std::cerr << "[FATAL] Failed to initialize application paths.\n";
        return -1;
    }

    CLogger::Get().RegisterSink(std::make_unique<CConsoleSink>());
    CLogger::Get().RegisterSink(std::make_unique<CFileSink>());

    QApplication app(argc, argv);
    if (!CEditor::Get().Initialize())
    {
        ZENO_LOG(Error, "Failed to initialize editor.")
        return -1;
    }

    ZENO_LOG(Log, "Starting Zeno Pixel Editor.")

    int result = app.exec();
    ZENO_LOG(Log, "Application event loop exited with code %i.", result);

    CEditor::Get().Shutdown();
    return result;
}
