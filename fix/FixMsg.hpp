
#pragma once

#include <cstdint>
#include <cstddef>
#include <string_view>
#include <vector>

enum struct FixErrorCode : uint8_t
{
    none,
    tag_duplicate,
    malformed_value,
    bad_checksum
};

inline thread_local FixErrorCode fix_errcode = FixErrorCode::none;

enum struct FixMsgStatus
{
    Incomplete,
    Complete,
    Corrupt
};

struct FixField
{
    std::string_view tag;
    std::string_view value;
};

enum struct FixMsgType
{
    Undefined,
    Heartbeat,
    Logon,
    Logout,
    Reject,
    ResendRequest,
    SequenceRest,
    TestRequest
};

struct FixMsg
{
    FixMsgStatus status = FixMsgStatus::Incomplete;

	bool	has_capacity = false;
	size_t capacity = 0;  // FIX BodyLength (tag 9)
    size_t length = 0;    // Calculated BodyLength
    size_t checksum = 0;
	size_t total_byte = 0;
    
    FixMsgType type = FixMsgType::Undefined;

    std::string_view version;

    std::vector<FixField> fields;

    bool check_version(FixField field);
    bool check_length(FixField field);
    bool check_checksum(FixField field);
    bool check_structure(FixField field);
    bool check(FixField field);
    bool push(std::string_view tag, std::string_view value);

    void reset() noexcept;
};
