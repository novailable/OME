#include "Parser.hpp"

Parser::Parser() {}

Parser::~Parser() {}

bool    Parser::extract(std::string_view item, FixMsg& fix_msg)
{
    size_t  eq_pos = item.find('=');
    if (eq_pos != std::string_view::npos)
    {
		FixField	field;
		field.tag = item.substr(eq_pos);
		field.value = item.substr(eq_pos + 1);
		return (fix_msg.push(field));
	}
	fix_msg.status = FixMsgStatus::Corrupt;
    return (false);
}

// size_t	Parser::find()

FixMsg	Parser::try_extract(std::string_view raw, size_t &readByte)
{
	// if (readByte > raw.size())
	// 	return ;

	FixMsg	fix_msg;
	size_t	pos = 0, start = 0;
	while ((pos = raw.find(SOH, start)) != null)
	{
		if (!extract(raw.substr(start, pos - start), fix_msg))
			return fix_msg;
		start = pos + 1;
	}

}