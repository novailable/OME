// Session.hpp
#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace Fix {

    using ID     = std::string;
    using SeqNum = uint32_t;
    using TimeMS = uint64_t;

    

    struct Routing
    {
        ID sender_comp_id;
        ID sender_sub_id;
        ID target_comp_id;
        ID target_sub_id;
        ID behalf_comp_id;
        ID behalf_sub_id;
        ID deliver_comp_id;
    };

    struct Session
    {
        enum struct State : uint8_t 
        {
            Disconnected,
            AwaitingLogon,
            Active,
            AwaitingLogout
        };
        
        State state = State::Disconnected;
        std::string  session_name;
        Routing      routing;

        SeqNum next_in_seq  = 1;
        SeqNum next_out_seq = 1;

        uint32_t heartbeat_int_sec = 30; // Tag 108
        TimeMS   last_recv_ms      = 0;
        TimeMS   last_send_ms      = 0;

        bool dup_flag      = false; // Tag 43
        bool reset_seq_num = false; // Tag 141
    };

    bool process(Msg& msg, Session& session);

} // namespace Fix