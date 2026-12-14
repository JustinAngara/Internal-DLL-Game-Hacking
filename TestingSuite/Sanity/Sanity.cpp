#include "Sanity.h"
#include "Tests.h"
void Sanity::setup()
{
	if constexpr (CURR_PROJ & ANTI_CHEAT)
	{ 
		populateTestCases(
			{ 
				TestCase{ tc0 }
			}
		);
	}
	if constexpr (CURR_PROJ & CHEAT_ENG)
	{
		populateTestCases(
			{ 
				TestCase{ tc1 }
			}
		);
	}
	if constexpr (CURR_PROJ & LOADER)
	{

		populateTestCases(
			{ 
				TestCase{ tc2 }
			}
		);
				
	}
}