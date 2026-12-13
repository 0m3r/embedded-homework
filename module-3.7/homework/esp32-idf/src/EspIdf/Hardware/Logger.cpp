#include "EspIdf/Hardware/Logger.hpp"

#include <cstdio>

void Logger::log(const char* message)
{
    std::printf("%s", message);
    std::fflush(stdout);
}
