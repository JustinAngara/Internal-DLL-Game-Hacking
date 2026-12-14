#pragma once
#include "Smoke.h"
#include "../Shared/Macros.h"

void Smoke::Setup()
{
	if constexpr (CURR_PROJ & ANTI_CHEAT)
	{ 
		populateTestCases(
			{ 
				test_ex_3 
			}
		);
	}
	if constexpr (CURR_PROJ & CHEAT_ENG)
	{
		populateTestCases(
			{ 
				test_ex_2 
			}
		);
	}
	if constexpr (CURR_PROJ & LOADER)
	{

		populateTestCases(
			{ 
				test_ex_1 
			}
		);

	}
}