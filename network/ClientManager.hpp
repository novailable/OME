#pragma once

#include <unordered_map>
#include <memory>

#include "Reactor.hpp"
#include "Client.hpp"
#include "FixSession.hpp"

class Client;

class   ClientManager
{
    private:
        Reactor    *_reactor;
        std::unordered_map<int, std::unique_ptr<Client>>    _clients;
        // std::vector<std::pair<std::string, int>>    _messages;
        std::unordered_map<uint32_t, Fix::Session> _sessions;

    public:
        ClientManager();

        // ClientManager(Reactor &reactor);
        void    set_reactor(Reactor& reactor);
        void    create(int fd, sockaddr_in addr);
        void    remove(int fd);
        // void    add_message(std::string *msg);
};
