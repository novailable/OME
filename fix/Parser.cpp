#include "Parser.hpp"

bool Parser::extract(std::string_view item)
{
    size_t eq_pos = item.find('=');
    if (eq_pos == std::string_view::npos)
    {
        _current_msg.status = FixMsgStatus::Corrupt;
        return false;
    }
    return _current_msg.push(item.substr(0, eq_pos), item.substr(eq_pos + 1));
}

bool Parser::try_extract(std::string_view raw, size_t& readByte, FixMsg& out)
{
    size_t start = 0;
    size_t pos   = 0;
    readByte     = 0;

    while ((pos = raw.find(SOH, start)) != null)
    {
        extract(raw.substr(start, pos - start));
        start = pos + 1;

        // Every complete tag up to `start` is now safely stored in `_current_msg`
        readByte = start;

        if (_current_msg.status == FixMsgStatus::Complete ||
            _current_msg.status == FixMsgStatus::Corrupt)
        {
            out = std::move(_current_msg);
            _current_msg.reset(); // Ready for the next FIX message
            return true;
        }
    }

    // Reached end of current TCP chunk mid-tag (no trailing SOH yet).
    // `readByte` equals the exact offset after the last complete SOH tag,
    // so next time `Client` passes `raw` starting right at the unfinished tag!
    return false;
}

