#pragma once

namespace Core
{

using AssetHandle = UUID;

// Số 0 là handle không hợp lệ
constexpr AssetHandle AssetHandle_None(0ull);

} // namespace Core