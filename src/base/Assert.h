#include "base/Log.h"

#if defined(_MSC_VER)
    #define DEBUG_BREAK __debugbreak()
#elif defined(__GNUC__) || defined(__clang__)
    #define DEBUG_BREAK __builtin_trap()
#else
    #define DEBUG_BREAK
#endif

#ifdef CORE_DEBUG
    #define CORE_ASSERT(condition, ...) \
        do { \
            if (!(condition)) { \
                CORE_FATAL("Assertion Failed: " #condition " | " __VA_ARGS__); \
                DEBUG_BREAK; \
            } \
        } while(false)
#else
    #define CORE_ASSERT(condition, ...) do { (void)(condition); } while(false)
#endif