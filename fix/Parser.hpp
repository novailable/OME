#pragma once

#include <string_view>
#include "FixMsg.hpp"

#ifndef SOH
#define SOH	'\x01'
#endif

class	Parser
{
	private:
		// static constexpr uint8_t	SOH = '\x01';
		static constexpr std::size_t	null = std::string_view::npos;
		std::string_view	_version;

		bool	extract(std::string_view item, FixMsg &fix_msg);

	public:
		Parser();
		~Parser();

		// FixMsg	try_extract(std::vector<uint8_t>& raw, size_t& readByte);
		FixMsg	try_extract(std::string_view raw, size_t& readByte);
};
