#pragma once
#include <string>

#include "../Network/Network.h"
class Service
{
public:
	void StartServer();
	bool isServerOn();
	
protected:

private:
	std::string m_name{};
	Network     m_network{};

};