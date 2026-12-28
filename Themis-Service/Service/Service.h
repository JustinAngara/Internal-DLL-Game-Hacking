#pragma once
#include <string>

#include "../Network/Network.h"
class Service
{
public:
	Service(std::string name = "name me")
		: m_name(name) { }

	void StartServer();
	bool isServerOn();
	
protected:

private:
	std::string m_name{};
	Network     m_network{};
	bool		m_isServerOn{ false };

};