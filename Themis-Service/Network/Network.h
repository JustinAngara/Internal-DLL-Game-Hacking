#pragma once
#include <string>
#include <cstdint>

class Network
{
public:
	void StartServer();
private:
	std::string m_ipaddr{};
	uint16_t    port{};

};
