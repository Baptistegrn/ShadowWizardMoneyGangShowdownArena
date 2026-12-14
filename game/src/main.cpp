#include <baertgame/dev/engine_loggers.hpp>

using namespace baert;

int main(int argc, char** argv)
{
    InitEngineLoggers(quill::LogLevel::Debug, LogDestination::Console);

    LOG_INFO(network_logger, "Hello World!");
    LOG_INFO(physics_logger, "Hello World!");
    LOG_INFO(graphics_logger, "Hello World!");
    LOG_INFO(assets_logger, "Hello World!");

    return 0;
}