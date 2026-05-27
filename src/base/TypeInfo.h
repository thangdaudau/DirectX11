#pragma once

namespace Core
{

template<typename Type>
[[nodiscard]] constexpr std::string_view GetTypeName() noexcept
{
#if defined(__clang__)
    // Format của Clang: "constexpr std::string_view Core::GetTypeName() [Type = MyClass]"
    std::string_view name = __PRETTY_FUNCTION__;
    size_t start = name.find("[Type = ") + 8;
    size_t end = name.find(']', start);
    name = name.substr(start, end - start);

#elif defined(__GNUC__)
    // Format của GCC: "constexpr std::string_view Core::GetTypeName() [with Type = MyClass; ...]"
    std::string_view name = __PRETTY_FUNCTION__;
    size_t start = name.find("[with Type = ") + 13;
    
    // GCC hay in thêm các template args khác sau dấu phẩy/chấm phẩy, nên ta cắt ở ';' hoặc ']' đầu tiên sau start
    size_t end = name.find(';', start);
    if (end == std::string_view::npos) {
        end = name.find(']', start);
    }
    name = name.substr(start, end - start);

#elif defined(_MSC_VER)
    // Format của MSVC: "class std::basic_string_view<char,struct std::char_traits<char> > __cdecl Core::GetTypeName<struct Core::MyClass>(void) noexcept"
    std::string_view name = __FUNCSIG__;
    
    // Cắt lấy phần nằm giữa < và >
    std::string_view prefix = "GetTypeName<";
    size_t start = name.find(prefix) + prefix.length();
    size_t end = name.find_last_of('>');
    name = name.substr(start, end - start);

    // Cạo sạch rác đặc sản của MSVC
    if (name.starts_with("struct ")) {
        name.remove_prefix(7);
    } else if (name.starts_with("class ")) {
        name.remove_prefix(6);
    } else if (name.starts_with("enum ")) {
        name.remove_prefix(5);
    }
#else
    return "UnknownType";
#endif

    // [TÙY CHỌN] Nếu bạn ghét luôn cả Namespace và chỉ muốn lấy tên Class gốc
    // Ví dụ: "Core::IDComponent" -> "IDComponent"
    /*
    size_t lastColon = name.find_last_of(':');
    if (lastColon != std::string_view::npos) {
        name.remove_prefix(lastColon + 1);
    }
    */

    return name;
}

} // namespace Core
