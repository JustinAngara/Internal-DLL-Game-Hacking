#pragma once
#include "../Network/Network.h"
#include "../Service/Service.h"
class APIGateway : public Network
{
public:
	
private:
	std::vector<Service> m_services{};
};