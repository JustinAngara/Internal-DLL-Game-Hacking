#pragma once
#include <string>

#include "../Network/Network.h"
class Service
{
public:
	
protected:
	void StartServer();
	bool isServerOn();

private:
	Network     m_network{};
	std::string m_name{};

};