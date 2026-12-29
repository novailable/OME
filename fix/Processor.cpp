#include "Msg.hpp"
#include "Session.hpp"

// 35=A|49=CLIENT01|56=BROKER01|50=TRADING_DESK|57=ORDER_ROUTING|
// 115=CLIENT_FIRM|116=TRADER01|128=BROKER_GATEWAY|34=126|43=N|52=20261228-09:00:00.000|97=N|98=0|
// 108=30|141=N|553=CLIENT_USER|554=PASSWORD_PLACEHOLDER|95=16|96=ABCDEFGHIJKLMNOP|789=126|383=65536|464=Y|10=XXX|
using namespace Fix;

bool    process(Msg msg)
{
    Msg::Field    type_field = msg.fields[2];

    if (type_field.tag != 35)
    {
        fix_errcode = ErrorCode::malformed_value;
        return false;
    }

    if (type_field.tag == 'A')
    {
        Fix::Session  session;
        sessio
    }
    
}