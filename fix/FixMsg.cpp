
#include "FixMsg.hpp"

#include <charconv>
#include <system_error>
#include "Parser.hpp"
#include "Utils.hpp"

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
        check_structure(field) &&
        check_version(field) &&
        check_length(field) &&
        check_checksum(field)
    );
}

bool    FixMsg::check_structure(FixField field)
{
    if (status != FixMsgStatus::Incomplete)
        return false;

    // FIX messages start with tag 8, followed by tag 9.
    if (fields.empty() && field.tag != "8")
        return false;

    if (fields.size() == 1 && field.tag != "9")
        return false;

    if (fields.size() == 3 && field.tag != "35")
        return false;

    if (!to_num(field.tag))
        return false;
    return true;
}

bool    FixMsg::push(std::string_view tag, std::string_view value)
{
    FixField    field;

    if (!to_num(tag))
    {
        fix_errcode = FixErrorCode::malformed_value;
        return (false);
    }

    field.tag = tag;
    field.value = value;

    if (!check(field))
    {
        status = FixMsgStatus::Corrupt;
        return false;
    }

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

void    FixMsg::reset() noexcept
{
    status = FixMsgStatus::Incomplete;
    type = FixMsgType::Undefined;
    has_capacity = false;
    capacity = 0;
    length = 0;
    checksum = 0;
    total_byte = 0;
    version = {};
    // raw_msg_type = {};
    // sender_comp_id = {};
    // target_comp_id = {};
    // sending_time = {};
    // seq_num = 0;
    // has_seq_num = false;
    fields.clear();
}
