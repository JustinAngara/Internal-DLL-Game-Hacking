#pragma once
#include <vector>
#include <memory>
#include "../Service/Service.h"

namespace APIGateway
{
	inline std::vector<std::unique_ptr<Service>> ServiceList{};

	void AddService(std::unique_ptr<Service> s);
	void PopulateServiceList();
	bool PerformAllHealthChecks();
}