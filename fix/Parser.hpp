#pragma once

#include <string_view>
#include "FixMsg.hpp"

#ifndef SOH
#define SOH '\x01'
#endif

class Parser
{
private:
    static constexpr std::size_t null = std::string_view::npos;
    FixMsg _current_msg; // Persists across partial TCP recv() calls

    bool extract(std::string_view item);

public:
    Parser() = default;
    ~Parser() = default;

    // Consumes complete SOH-delimited tags from `raw`, advancing `readByte`
    // for every tag already stored in `_current_msg`.
    // Returns true when a Complete or Corrupt message is ready in `out`.
    FixMsgStatus try_extract(std::string_view raw, size_t& readByte, FixMsg& out);
};
