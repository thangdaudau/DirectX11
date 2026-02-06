#pragma once

template<typename T>
using ComPtr = Microsoft::WRL::ComPtr<T>;


template<typename T>
using Ref = std::shared_ptr<T>;

template<typename T, typename... H>
[[nodiscard]] inline Ref<T> CreateRef(H&&... args) {
  return std::make_shared<T>(std::forward<H>(args)...);
}


template<typename T>
using Scope = std::unique_ptr<T>;

template<typename T, typename... H>
[[nodiscard]] inline Scope<T> CreateScope(H&&... args) {
  return std::make_unique<T>(std::forward<H>(args)...);
}