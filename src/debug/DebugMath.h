#pragma once

template <>
struct fmt::formatter<DirectX::XMVECTOR>
{
    constexpr auto parse(fmt::format_parse_context& ctx)
    {
        return ctx.begin();
    }

    template <typename FormatContext>
    auto format(const DirectX::XMVECTOR& v, FormatContext& ctx) const
    {
        DirectX::XMFLOAT4 f;
        DirectX::XMStoreFloat4(&f, v);
        return fmt::format_to(
            ctx.out(),
            "({}, {}, {}, {})",
            f.x, f.y, f.z, f.w
        );
    }
};
