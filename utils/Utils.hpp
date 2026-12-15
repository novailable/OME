#pragma once

#include <system_error>
#include <iostream>
#include <type_traits>
#include <charconv>
#include <string_view>

[[noreturn]] inline void throw_(const char *msg)
{
    throw   std::system_error(errno, std::generic_category(), msg);
}

template <typename T>
    requires (std::is_arithmetic_v<T> && !std::is_same_v<std::remove_cv_t<T>, bool>)
[[nodiscard]] constexpr bool to_num(std::string_view sv, T& out) noexcept {
    if (sv.empty()) {
        return false;
    }
    const char* begin = sv.data();
    const char* end   = begin + sv.size();
    auto [ptr, ec]    = std::from_chars(begin, end, out);
    return ec == std::errc{} && ptr == end;
}


template <typename T>
    requires (std::is_arithmetic_v<T> && !std::is_same_v<std::remove_cv_t<T>, bool>)
[[nodiscard]] constexpr bool to_num(std::string_view value, T& result) noexcept
{
    if (value.empty())
        return false;
    const char* begin = value.data();
    const char* end   = begin + value.size();
    auto [ptr, ec]    = std::from_chars(begin, end, result);
    return ec == std::errc{} && ptr == end;
}

// 1-argument validation overload: checks if `value` is a valid number without needing an output variable
[[nodiscard]] constexpr bool to_num(std::string_view value) noexcept
{
    size_t dummy = 0;
    return to_num(value, dummy);
}