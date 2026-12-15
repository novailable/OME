#include "FixMsg.hpp"



void    process(FixMsg msg)
{
    FixField    msg_type = msg.fields[3];

    if (msg_type.tag != "35")
        return ;
    if (msg_type.value == "A")
        msg.type = FixMsgType::Logon;
    if (msg)
}