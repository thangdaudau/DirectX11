#pragma once

namespace Core
{
//

class UUID
{
public:
    UUID();
    explicit constexpr UUID(uint64_t uuid) : m_val(uuid) {};

    explicit constexpr operator uint64_t() const { return m_val; }
    bool operator==(const UUID& other) const { return m_val == other.m_val; }
    bool operator<(const UUID& other) const { return m_val < other.m_val; }

private:
    uint64_t m_val;
};

} // namespace Core

namespace std
{

template<>
struct hash<Core::UUID>
{
    size_t operator()(const Core::UUID& uuid) const noexcept {
        return hash<uint64_t>{}(static_cast<uint64_t>(uuid));
    }
};

} // namespace std