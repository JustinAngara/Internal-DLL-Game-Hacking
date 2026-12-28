#pragma once
#include <string>
#include <iostream>
#include <winsock2.h>     
#include <ws2tcpip.h>
#include <string>

#pragma comment (lib, "ws2_32.lib")

class ClientNetwork
{
public:
	ClientNetwork(const std::string& ipAddr = "127.0.0.1", uint16_t port = 54000)
		: m_ipAddr(ipAddr), m_port(port){  }
	void sendPayload();
private:
	std::string m_ipAddr{};
	uint16_t    m_port{};
	
};