#include "Runner.h"
#include <iostream>

#include "../Sanity/Sanity.h"
#include "../Smoke/Smoke.h"
#include "../Regression/Regression.h"
void Runner::Run()
{
	Sanity s{};
	Smoke sm{};
	Regression r{};

	s.runSuite();
	sm.runSuite();
	r.runSuite();


	
	s.saveAnalysis();
	sm.printAnalysis();
	r.printAnalysis();
}


int main()
{
	Runner::Run();
}
