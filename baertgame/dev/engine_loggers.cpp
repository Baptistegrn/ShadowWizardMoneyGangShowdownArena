#include "engine_loggers.hpp"

namespace baert
{
quill::Logger *gameplay_logger = nullptr;
quill::Logger *network_logger = nullptr;
quill::Logger *physics_logger = nullptr;
quill::Logger *graphics_logger = nullptr;
quill::Logger *assets_logger = nullptr;
quill::Logger *input_logger = nullptr;
quill::Logger *audio_logger = nullptr;

void InitEngineLoggers(quill::LogLevel log_level, LogDestination log_destination)
{
    if (!gameplay_logger)
        gameplay_logger = NewLogger("gameplay", log_level, log_destination);
    if (!network_logger)
        network_logger = NewLogger("network", log_level, log_destination);
    if (!physics_logger)
        physics_logger = NewLogger("physics", log_level, log_destination);
    if (!graphics_logger)
        graphics_logger = NewLogger("graphics", log_level, log_destination);
    if (!assets_logger)
        assets_logger = NewLogger("assets", log_level, log_destination);
    if (!input_logger)
        input_logger = NewLogger("input", log_level, log_destination);
    if (!audio_logger)
        input_logger = NewLogger("audio", log_level, log_destination);
}
} // namespace baert