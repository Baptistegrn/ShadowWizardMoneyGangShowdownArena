#include "globals.hpp"

#include "baertgame/dev/engine_loggers.hpp"

boost::asio::io_context &TestContext()
{
    static boost::asio::io_context ioc;
    return ioc;
}

void InitEngineTest()
{
    static bool initialized = false;
    if (!initialized)
    {
        baert::InitEngineLoggers(quill::LogLevel::Debug, baert::LogDestination::Console);
        initialized = true;
    }
}