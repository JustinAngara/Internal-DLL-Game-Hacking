#pragma once
#include <string>
#include <iostream>
#include "../ext/http/httplib.h"
#include "Payload.h"

class ClientNetwork
{
public:
	ClientNetwork(const std::string& ipAddr = "127.0.0.1", uint16_t port = 54000)
		: m_ipAddr(ipAddr), m_port(port){  }
	std::vector<uint8_t> serialize(const C2S::STDPayload& p);
	bool sendPayload(const C2S::STDPayload& payload, const std::string& route);
private:
	std::string m_ipAddr{};
	uint16_t    m_port{};
	
};