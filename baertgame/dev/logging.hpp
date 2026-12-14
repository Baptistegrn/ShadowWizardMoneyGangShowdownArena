#pragma once
#include "baertgame/common.hpp"

#include <quill/Logger.h>
#include <quill/LogMacros.h>

namespace baert
{
enum class LogDestination
{
    Console,
    File,
};

quill::Logger *NewLogger(string_view name, quill::LogLevel log_level, LogDestination log_destination);

constexpr quill::LogLevel DefaultLogLevel()
{
#ifndef NDEBUG
    return quill::LogLevel::Debug;
#else
    return quill::LogLevel::Info;
#endif
}

constexpr LogDestination DefaultLogDestination()
{
#ifndef NDEBUG
    return LogDestination::Console;
#else
    return LogDestination::File;
#endif
}
} // namespace baert