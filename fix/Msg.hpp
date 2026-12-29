#pragma once

#include <cstdint>
#include <cstddef>
#include <string_view>
#include <vector>

namespace Fix
{
    enum struct ErrorCode : uint8_t
    {
        none,
        tag_duplicate,
        malformed_value,
        bad_checksum
    };

    inline thread_local ErrorCode fix_errcode = ErrorCode::none;

    struct Msg
    {
        struct Field
        {
            uint32_t tag;
            std::string_view value;
        };

        enum struct Status
        {
            Incomplete,
            Complete,
            Corrupt
        };

        enum struct Type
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

        Status status = Status::Incomplete;

        bool has_capacity = false;
        size_t capacity = 0;
        size_t length = 0;
        size_t checksum = 0;
        size_t total_byte = 0;

        Type type = Type::Undefined;

        std::string_view version;
        std::vector<Field> fields;

        bool check_version(Field field);
        bool check_length(Field field);
        bool check_checksum(Field field);
        bool check_structure(Field field);
        bool check(Field field);
        bool push(std::string_view tag, std::string_view value);

        void reset() noexcept;
    };
}
