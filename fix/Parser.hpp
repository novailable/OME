#pragma once

#include <string_view>
#include "Msg.hpp"

#ifndef SOH
#define SOH '\x01'
#endif

namespace   Fix
{
    class Parser
    {
        private:
            static constexpr std::size_t null = std::string_view::npos;
            Msg _current_msg; // Persists across partial TCP recv() calls

            bool extract(std::string_view item);

        public:
            Parser() = default;
            ~Parser() = default;

            // Consumes complete SOH-delimited tags from `raw`, advancing `readByte`
            // for every tag already stored in `_current_msg`.
            // Returns true when a Complete or Corrupt message is ready in `out`.
            Msg::Status try_extract(std::string_view raw, size_t& readByte, Msg& out);
    };
}
