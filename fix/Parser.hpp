#pragma once

#include <string_view>
#include "FixMsg.hpp"

class	Parser
{
	private:
		static constexpr uint8_t	SOH = '\x01';
		static constexpr std::size_t	null = std::string_view::npos;
		std::string_view	_version;
		size_t	_read_pos = 0;

		bool	extract(std::string_view item, FixMsg &fix_msg);

	public:
		Parser();
		~Parser();

		FixMsg	try_extract(std::string_view raw);
}