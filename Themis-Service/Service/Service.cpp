#include "Service.h"


void Service::StartServer()
{
	m_isServerOn = true;

	m_network.StartServer();
}