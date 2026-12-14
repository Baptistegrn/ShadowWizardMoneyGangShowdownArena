#pragma once
#include "logging.hpp"

namespace baert
{
extern quill::Logger* networkLogger;
extern quill::Logger* physicsLogger;
extern quill::Logger* graphicsLogger;
extern quill::Logger* assetsLogger;

void InitEngineLoggers(quill::LogLevel log_level, LogDestination log_destination);
}