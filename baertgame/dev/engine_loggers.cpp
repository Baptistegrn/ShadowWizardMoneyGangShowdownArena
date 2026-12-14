#include "engine_loggers.hpp"

namespace baert
{
quill::Logger* networkLogger = nullptr;
quill::Logger* physicsLogger = nullptr;
quill::Logger* graphicsLogger = nullptr;
quill::Logger* assetsLogger = nullptr;

void InitEngineLoggers(quill::LogLevel log_level, LogDestination log_destination)
{
    networkLogger = NewLogger("network", log_level, log_destination);
    physicsLogger = NewLogger("physics", log_level, log_destination);
    graphicsLogger = NewLogger("graphics", log_level, log_destination);
    assetsLogger = NewLogger("assets", log_level, log_destination);
}
}