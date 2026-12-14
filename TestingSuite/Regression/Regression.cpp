#include "Regression.h"
#include "Tests.h"

void Regression::setup()
{
	if constexpr (CURR_PROJ & ANTI_CHEAT)
	{
		populateTestCases({ tc2000, tc2001, tc2002 });
	}
	if constexpr (CURR_PROJ & CHEAT_ENG)
	{
		populateTestCases({ tc2100, tc2101, tc2102, tc2103, tc2104 });
	}
	if constexpr (CURR_PROJ & LOADER)
	{
		populateTestCases({ tc2200 });
	}
}
