#pragma once

#include <spdlog/spdlog.h>
#include <spdlog/fmt/ostr.h>

#include "ptr.h"

namespace Core
{

class Log
{
public:
    static void Init();

    inline static Ref<spdlog::logger>& GetLogger() { return s_logger; }

private:
    static Ref<spdlog::logger> s_logger;
};

} // namespace Core

// --- MACROS ---
#define CORE_TRACE(...)    ::Core::Log::GetLogger()->log(spdlog::source_loc{__FILE__, __LINE__, SPDLOG_FUNCTION}, spdlog::level::trace, __VA_ARGS__)
#define CORE_INFO(...)     ::Core::Log::GetLogger()->log(spdlog::source_loc{__FILE__, __LINE__, SPDLOG_FUNCTION}, spdlog::level::info, __VA_ARGS__)
#define CORE_WARN(...)     ::Core::Log::GetLogger()->log(spdlog::source_loc{__FILE__, __LINE__, SPDLOG_FUNCTION}, spdlog::level::warn, __VA_ARGS__)
#define CORE_ERROR(...)    ::Core::Log::GetLogger()->log(spdlog::source_loc{__FILE__, __LINE__, SPDLOG_FUNCTION}, spdlog::level::err, __VA_ARGS__)
#define CORE_FATAL(...)    ::Core::Log::GetLogger()->log(spdlog::source_loc{__FILE__, __LINE__, SPDLOG_FUNCTION}, spdlog::level::critical, __VA_ARGS__)
