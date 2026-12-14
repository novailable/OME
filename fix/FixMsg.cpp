
#include "FixMsg.hpp"

#include <charconv>
#include <system_error>
#include "Parser.hpp"

static bool to_num(std::string_view value, size_t &result)
{
    if (value.empty())
        return false;

    size_t number = 0;

    auto [ptr, ec] = std::from_chars(
        value.data(),
        value.data() + value.size(),
        number
    );

    if (ec != std::errc() || ptr != value.data() + value.size())
        return false;

    result = number;
    return true;
}

bool FixMsg::check_version(FixField field)
{
    if (field.tag != "8")
        return true;

    if (!version.empty())
    {
        fix_errcode = FixErrorCode::tag_duplicate;
        return false;
    }

    if (field.value.empty())
    {
        fix_errcode = FixErrorCode::malformed_value;
        return false;
    }

    version = field.value;
    return true;
}

bool FixMsg::check_length(FixField field)
{
    if (field.tag != "9")
        return true;

    if (has_capacity || version.empty())
    {
        fix_errcode = FixErrorCode::tag_duplicate;
        return false;
    }

    if (!to_num(field.value, capacity))
    {
        fix_errcode = FixErrorCode::malformed_value;
        return false;
    }
    has_capacity = true;
    return true;
}

bool FixMsg::check_checksum(FixField field)
{
    if (field.tag != "10")
        return true;

    if (!has_capacity)
    {
        fix_errcode = FixErrorCode::malformed_value;
        return false;
    }

    if (!to_num(field.value, checksum) || checksum > 255)
    {
        fix_errcode = FixErrorCode::malformed_value;
        return false;
    }

    if ((total_byte % 256) != checksum)
    {
        fix_errcode = FixErrorCode::bad_checksum;
        return false;
    }

    if (length != capacity)
    {
        fix_errcode = FixErrorCode::malformed_value;
        return false;
    }

    return true;
}

bool FixMsg::check(FixField field)
{
    return (
        check_version(field) &&
        check_length(field) &&
        check_checksum(field)
    );
}

bool FixMsg::push(FixField field)
{
    if (status != FixMsgStatus::Incomplete)
        return false;

    // FIX messages start with tag 8, followed by tag 9.
    if (fields.empty() && field.tag != "8")
        return false;

    if (fields.size() == 1 && field.tag != "9")
        return false;

    if (!check(field))
        return false;

    // Calculate BodyLength from fields after tag 9,
    // excluding tag 10.

    if (field.tag != "10")
    {
        if (fields.size() >= 2)
            length += field.tag.size()  + 2 + field.value.size();
        for (unsigned char c : field.tag)
            total_byte += c;
        for (unsigned char c : field.value)
            total_byte += c;
        total_byte += '=' + SOH;
    }
    fields.push_back(field);

    if (field.tag == "10")
        status = FixMsgStatus::Complete;

    return true;
}
