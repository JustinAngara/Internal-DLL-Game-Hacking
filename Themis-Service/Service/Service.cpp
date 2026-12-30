#include "Service.h"


bool Service::startService()
{
	m_isServerOn = true;
	std::cout << "service on\n";
	m_network.startServer();
	return true;
}