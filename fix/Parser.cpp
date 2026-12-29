#include "Parser.hpp"

using namespace Fix;

bool Parser::extract(std::string_view item)
{
    size_t eq_pos = item.find('=');
    if (eq_pos == std::string_view::npos)
    {
        _current_msg.status = Msg::Status::Corrupt;
        return false;
    }
    return _current_msg.push(item.substr(0, eq_pos), item.substr(eq_pos + 1));
}

Fix::Msg::Status    Parser::try_extract(std::string_view raw, size_t& readByte, Fix::Msg& out)
{
    size_t start = 0;
    size_t pos   = 0;

    while ((pos = raw.find(SOH, start)) != null)
    {
        extract(raw.substr(start, pos - start));
        start = pos + 1;

        if (_current_msg.status == Msg::Status::Complete ||
            _current_msg.status == Msg::Status::Corrupt)
        {
            readByte += start;
            out = std::move(_current_msg);
            _current_msg.reset(); // Ready for the next FIX message
            return out.status;
        }
    }

    // Reached end of current TCP chunk mid-tag (no trailing SOH yet).
    // `readByte` equals the exact offset after the last complete SOH tag,
    // so next time `Client` passes `raw` starting right at the unfinished tag!
    readByte += start;
    return Msg::Status::Incomplete;
}

