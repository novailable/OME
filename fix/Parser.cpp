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
    return (false);
}

FixMsg	Parser::try_extract(std::string_view raw)
{
	if (_read_pos > raw.size())
		return ;
	FixMsg	fix_msg;

	size_t	pos = 0;
	while ((pos = raw.find(SOH)) != null)
	{
		if (!extract(raw.substr(_read_pos, pos), fix_msg))
		{
			fix_msg.status = FixMsgStatus::Corrupt;
			return ;
		}
	}

}