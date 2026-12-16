#include "Runner.h"
#include <iostream>
#include <vector>
#include <string>

#include "../Sanity/Sanity.h"
#include "../Smoke/Smoke.h"
#include "../Regression/Regression.h"
#include "../Interactive/Interactive.h"

int Runner::Run(bool interactive)
{
	Sanity s{};
	Smoke sm{};
	Regression r{};

	std::vector<Suite*> suites{ &s, &sm, &r };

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

	// tally failures across every suite so the caller can set the exit code
	int failures = 0;
	for (auto* p : suites)
		for (const auto& tc : p->getCases())
			if (tc.isRan && !tc.isPassed) ++failures;

	return failures;
}


int main(int argc, char** argv)
{
	bool interactive = true;
	for (int i = 1; i < argc; ++i)
	{
		std::string a = argv[i];
		if (a == "--report" || a == "-r") interactive = false;   // force static tables
	}
	// non-zero exit when any case failed, so CI (and `--report`) reflects pass/fail
	return Runner::Run(interactive) == 0 ? 0 : 1;
}
