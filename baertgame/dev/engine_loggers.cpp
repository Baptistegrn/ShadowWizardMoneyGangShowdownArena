#include "engine_loggers.hpp"

namespace baert
{
quill::Logger* network_logger = nullptr;
quill::Logger* physics_logger = nullptr;
quill::Logger* graphics_logger = nullptr;
quill::Logger* assets_logger = nullptr;

void InitEngineLoggers(quill::LogLevel log_level, LogDestination log_destination)
{
    network_logger = NewLogger("network", log_level, log_destination);
    physics_logger = NewLogger("physics", log_level, log_destination);
    graphics_logger = NewLogger("graphics", log_level, log_destination);
    assets_logger = NewLogger("assets", log_level, log_destination);
}
}