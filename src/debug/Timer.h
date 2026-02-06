#pragma once

namespace Core
{

class Timer
{
public:
    Timer()
    {
        Begin();
    }

    // Bắt đầu đo (Reset lại mốc thời gian)
    void Begin()
    {
        m_StartTime = std::chrono::high_resolution_clock::now();
    }

    // Kết thúc đo và trả về thời gian trôi qua (tính bằng mili-giây - ms)
    // Ví dụ: trả về 16.6f nghĩa là 16.6ms
    float End()
    {
        auto endTime = std::chrono::high_resolution_clock::now();
        
        auto start = std::chrono::time_point_cast<std::chrono::microseconds>(m_StartTime).time_since_epoch().count();
        auto end = std::chrono::time_point_cast<std::chrono::microseconds>(endTime).time_since_epoch().count();
        
        auto duration = end - start;
        
        // Trả về ms (microsecond * 0.001)
        return duration * 0.001f;
    }

    // Helper: Trả về micro-giây (us) nếu muốn đo những thứ siêu nhanh
    float EndMicros()
    {
        auto endTime = std::chrono::high_resolution_clock::now();
        auto start = std::chrono::time_point_cast<std::chrono::microseconds>(m_StartTime).time_since_epoch().count();
        auto end = std::chrono::time_point_cast<std::chrono::microseconds>(endTime).time_since_epoch().count();
        return static_cast<float>(end - start);
    }

private:
    std::chrono::time_point<std::chrono::high_resolution_clock> m_StartTime;
};

// =======================================================================
// BONUS: Scoped Timer (Tự động đo khi hết scope)
// Dùng để đo function block: { ScopedTimer t("Physics"); ...code... }
// =======================================================================
class ScopedTimer
{
public:
    ScopedTimer(const std::string& name)
        : m_Name(name)
    {
        m_Timer.Begin();
    }

    ~ScopedTimer()
    {
        float time = m_Timer.End();
        CORE_TRACE("[TIMER] {} took {} ms", m_Name, time);
    }
private:
    std::string m_Name;
    Timer m_Timer;
};

} // namespace Core