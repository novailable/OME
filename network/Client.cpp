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
				_buffer.insert(_buffer.end(), buffer, buffer + bytes);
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
		}

		extract_msg();
	}
}

void	Client::extract_msg()
{
	while (_readByte < _buffer.size())
	{
		std::string_view raw(
			reinterpret_cast<const char*>(_buffer.data() + _readByte),
			_buffer.size() - _readByte
		);

		size_t consumed = 0;
		FixMsg fix_msg = _parser.try_extract(raw, consumed);

		if (fix_msg.status == FixMsgStatus::Incomplete)
			break; // Wait for more bytes from the network

		if (fix_msg.status == FixMsgStatus::Corrupt)
		{
			// Handle bad message / disconnect
			cleanup();
			return;
		}
		_readByte += consumed;
	}

	if (_readByte > 0)
	{
		_buffer.erase(_buffer.begin(), _buffer.begin() + _readByte);
		_readByte = 0;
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

