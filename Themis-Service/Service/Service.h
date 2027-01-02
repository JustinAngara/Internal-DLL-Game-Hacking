#pragma once
#include <string>

#include "../Network/Network.h"
class Service
{
public:
	Service(const std::string& name = "name me")
		: m_name(name) { }

public:
	bool startService();
	bool isServerOn() { return m_isServerOn; }
	
protected:

private:
	std::string m_name{};
	Network     m_network{};
	bool		m_isServerOn{ false };

};