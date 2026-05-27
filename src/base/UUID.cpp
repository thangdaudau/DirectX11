#include "UUID.h"

namespace Core
{
//
static std::mt19937_64 CreateSeededEngine()
{
    std::random_device rd;
    
    uint64_t hardwareEntropy = (static_cast<uint64_t>(rd()) << 32) | rd();
    uint64_t timestamp = std::chrono::high_resolution_clock::now().time_since_epoch().count();
    uint64_t threadHash = std::hash<std::thread::id>{}(std::this_thread::get_id());
    
    std::array<uint32_t, 6> seedData = {
        static_cast<uint32_t>(hardwareEntropy & 0xFFFFFFFF),
        static_cast<uint32_t>(hardwareEntropy >> 32),
        static_cast<uint32_t>(timestamp & 0xFFFFFFFF),
        static_cast<uint32_t>(timestamp >> 32),
        static_cast<uint32_t>(threadHash & 0xFFFFFFFF),
        static_cast<uint32_t>(threadHash >> 32)
    };
    
    std::seed_seq seq(seedData.begin(), seedData.end());
    return std::mt19937_64(seq);
}
static thread_local std::mt19937_64 s_engine = CreateSeededEngine();
static thread_local std::uniform_int_distribution<uint64_t> s_distribution;

UUID::UUID() : m_val(s_distribution(s_engine)) {}

} // namespace Core