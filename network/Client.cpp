#include "Client.hpp"
#include "ClientManager.hpp"

Client::Client(int fd, sockaddr_in addr, ClientManager *manager) : _fd(fd), _addr(addr), _manager(manager)
{
    _ip = inet_ntoa(_addr.sin_addr);
    _port = ntohs(_addr.sin_port);

    _fd.set_nblock();
    // _time = time(NULL);
    _buffer.reserve(4096);
    std::cout << "[client]\tclient connected\t\t| " << _ip << ":" 
                << _port << " | socket:" << _fd << std::endl;

}

Client::~Client()  {}


// "8=FIX.4.49=7335=A34=949=CLIENT152=20261208-17:48:48.73256=YOUR_SERVER98=0108=3010=142"

void    Client::handle(uint32_t events)
{
	if (events & READ)
	{
		constexpr   size_t  CHUNK = 4096;
		uint8_t		buffer[CHUNK];
		FixMsg		fix_msg;
		while(true)
		{
			ssize_t	bytes = recv(_fd, buffer, CHUNK, 0);
			if (bytes > 0)
			{
				std::cout << buffer << std::endl;
				_buffer.insert(_buffer.end(), buffer, buffer + bytes);
				_parser.try_extract(static_cast<std::string_view>(_buffer));
			}
			else if (bytes == 0)
			{
				cleanup();
				return ;
			}
			else if (errno == EAGAIN || errno == EWOULDBLOCK)
			 	break;
			cleanup();
			return ;
			// size_t  pre_size = _buffer.size();
			// _buffer.resize(pre_size + CHUNK);
			// ssize_t bytes = recv(_fd, _buffer.data() + pre_size, CHUNK, 0);
			// if (bytes > 0)
			// {
			// 	_buffer.resize(pre_size + static_cast<size_t>(bytes));
			// 	continue;
			// }
			// _buffer.resize(pre_size);
			// std::cout << "client : " << _buffer << std::endl;			
			// if (bytes == 0)
			// {
			// 	std::cout << "disconnected" << std::endl;
			// 	cleanup();
			// 	return ;
			// }
			// if (errno == EAGAIN || errno == EWOULDBLOCK)
			// 	break;
			// cleanup();
			// return ;
		}
	}
}

void    Client::cleanup()
{
    std::cout << "[client]\tclient disconnected\t\t| " << _ip << ":" 
                << _port << " | socket:" << _fd << std::endl;
    _manager->remove(_fd);

}

int Client::fd() const
{
    return (_fd);
}

