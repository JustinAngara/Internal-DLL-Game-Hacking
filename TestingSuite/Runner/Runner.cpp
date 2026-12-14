#include "Runner.h"
#include <iostream>
#include <vector>
#include <string>

#include "../Sanity/Sanity.h"
#include "../Smoke/Smoke.h"
#include "../Regression/Regression.h"
#include "../Integration/Integration.h"
#include "../Interactive/Interactive.h"

void Runner::Run(bool interactive)
{
	Sanity s{};
	Smoke sm{};
	Regression r{};
	Integration in{};

	std::vector<Suite*> suites{ &s, &sm, &r, &in };

	// run
	for (auto* p : suites) p->runSuite();

	// save analysis (writes the full SDET spec reports to disk)
	for (auto* p : suites) p->saveAnalysis();

	// interactive browser when we have a real console; otherwise the static tables
	if (interactive && Interactive::Available())
	{
		Interactive::Browse(suites);
	}
	else
	{
		for (auto* p : suites) p->printAnalysis();
	}
}


int main(int argc, char** argv)
{
	bool interactive = true;
	for (int i = 1; i < argc; ++i)
	{
		std::string a = argv[i];
		if (a == "--report" || a == "-r") interactive = false;   // force static tables
	}
	Runner::Run(interactive);
}
