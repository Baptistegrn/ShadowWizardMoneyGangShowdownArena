#pragma once
#include "logging.hpp"

namespace baert
{
extern quill::Logger *gameplay_logger;
extern quill::Logger *network_logger;
extern quill::Logger *physics_logger;
extern quill::Logger *graphics_logger;
extern quill::Logger *assets_logger;
extern quill::Logger *input_logger;
extern quill::Logger *audio_logger;

void InitEngineLoggers(quill::LogLevel log_level, LogDestination log_destination);
} // namespace baert