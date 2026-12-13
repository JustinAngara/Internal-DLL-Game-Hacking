#include "Runner.h"
#include <iostream>

#include "../Sanity/Sanity.h"
#include "../Smoke/Smoke.h"
#include "../Regression/Regression.h"
void Runner::Run()
{
	Sanity s;
	std::cout << s.getName();

}


int main()
{
	Runner::Run();
}
