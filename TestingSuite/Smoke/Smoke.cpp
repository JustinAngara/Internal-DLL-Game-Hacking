#pragma once
#include "Smoke.h"
#include "../Shared/Macros.h"

void Smoke::Setup()
{
#if   CURR_PROJ == ANTI_CHEAT
	populateTestCases();
#elif CURR_PROJ == CHEAT_ENG
	populateTestCases();

#elif CURR_PROJ == LOADER
	populateTestCases(
		{
			test_ex_1
		}
	);

#endif
}
