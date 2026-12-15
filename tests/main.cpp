#include <catch2/catch_session.hpp>
#include "globals.hpp"

int main(int argc, char *argv[])
{
    InitEngineTest();
    return Catch::Session().run(argc, argv);
}
