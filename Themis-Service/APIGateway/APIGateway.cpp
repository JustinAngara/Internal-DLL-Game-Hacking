#include "APIGateway.h"

void APIGateway::AddService(std::unique_ptr<Service> s)
{
	ServiceList.push_back(std::move(s));
}

void APIGateway::PopulateServiceList()
{
	ServiceList.clear();
	// ServiceList.push_back(std::make_unique<Service>("CDT"));
	// ServiceList.push_back(std::make_unique<Service>("Authentication"));
	// ServiceList.push_back(std::make_unique<Service>("Charon"));
}