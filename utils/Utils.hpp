#pragma once

#include <system_error>
#include <iostream>
#include <type_traits>
#include <charconv>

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