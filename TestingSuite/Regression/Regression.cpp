#pragma once
#include "Regression.h"
#include "../Shared/Macros.h"

void Regression::Setup()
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