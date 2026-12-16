#include "Log.h"
#include <spdlog/sinks/stdout_color_sinks.h>

namespace Core
{

std::shared_ptr<spdlog::logger> Log::s_logger;

void Log::Init()
{
    // Pattern: [Time] [Name] Message
    spdlog::set_pattern("%^[%T] [%s:%#] %n: %v%$");

    s_logger = spdlog::stdout_color_mt("CORE");
    s_logger->set_level(spdlog::level::trace);
}

} // namespace Core
