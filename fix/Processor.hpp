#pragma once

#include "FixMsg.hpp"

enum struct SessionState : uint8_t
{
    AwaitingLogon,
    Active,
    AwaitingLogout,
    Disconnected
};
