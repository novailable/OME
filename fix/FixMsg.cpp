#include "FixMsg.hpp"
#include "Utils.hpp"

bool	FixMsg::check_version(FixField field)
{
	if (field.tag == "8")
	{
		if (!version.empty())
		{
			fix_errcode = FixErrorCode::tag_duplicate;
			return false;
		}
		version = field.value;
	}
	return true;
}

bool	FixMsg::check_length(FixField field)
{
	if (field.tag == "9")
	{
		if (!capacity != 0)
		{
			fix_errcode = FixErrorCode::tag_duplicate;
			return false;
		}
		if (!to_num(field.value, capacity))
		{
			fix_errcode = FixErrorCode::malformed_value;
			return false;
		}
		return true;
	}
}

bool	FixMsg::check_checksum(FixField field)
{
	if (field.tag == "10")
	{
		if (checksum)
		{
			fix_errcode = FixErrorCode::tag_duplicate;
			return false;
		}
		if (!to_num(field.value, checksum))
		{
			fix_errcode = FixErrorCode::malformed_value;
			return false;
		}
		if (static_cast<uint8_t>(length % 256) != checksum)
		{
			fix_errcode = FixErrorCode::bad_checksum;
			return false;
		}
		return true;
	}
}

bool	FixMsg::check(FixField field)
{
	check_version(field);
	check_length(field);
}

bool	FixMsg::push(FixField field)
{
	if (check_version(field) && check_length(field) && check_checksum(field))
	{
		length = field.tag.size() + field.value.size() + 2;
		fields.push_back(field);
	}
	
}