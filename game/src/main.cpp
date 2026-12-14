#include <baertgame/dev/engine_loggers.hpp>

using namespace baert;

int main(int argc, char** argv)
{
    InitEngineLoggers(quill::LogLevel::Debug, LogDestination::Console);

    LOG_INFO(networkLogger, "Hello World!");
    LOG_INFO(physicsLogger, "Hello World!");
    LOG_INFO(graphicsLogger, "Hello World!");
    LOG_INFO(assetsLogger, "Hello World!");

    return 0;
}