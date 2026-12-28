#pragma once
#include <string>
#include <cstdint>

class Network
{
public:
	Network(std::string ipAddr = "127.0.0.1", uint16_t port = 54000)
		: m_ipAddr(ipAddr), m_port(port) { }
	void StartServer();
private:
	std::string m_ipAddr{};
	uint16_t    m_port{};

};
