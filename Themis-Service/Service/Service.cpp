#include "Service.h"


void Service::startServer()
{
	m_isServerOn = true;

	m_network.startServer();
}