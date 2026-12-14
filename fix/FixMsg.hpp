#pragma once

#include <string_view>
#include <vector>


enum struct	FixErrorCode : uint8_t
{
	none,
	tag_duplicate,
	malformed_value,
	bad_checksum
};

inline thread_local FixErrorCode fix_errcode = FixErrorCode::none;

enum struct	FixMsgStatus
{
	Incomplete,
	Complete,
	Corrupt
};

struct	FixField
{
	std::string_view	tag;
	std::string_view	value;
};


struct	FixMsg
{
	FixMsgStatus	status;
	size_t			capacity;
	size_t			length;
	size_t			checksum;
	std::string_view	version;
	size_t	checksum;
	std::vector<FixField>		fields;

	bool	check_version(FixField field);
	bool	check_length(FixField field);
	bool	check_checksum(FixField field);
	bool	check(FixField field);
	bool	push(FixField field);
};