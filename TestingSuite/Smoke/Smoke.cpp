#include "Smoke.h"
#include "Tests.h"

void Smoke::setup()
{
	if constexpr (CURR_PROJ & ANTI_CHEAT)
	{
		populateTestCases({
			tc1000, tc1001,
			tc1002, tc1003,
			tc1004, tc1005, tc1006, tc1007,
			tc1008, tc1009,
			tc1010, tc1011,
			tc1012, tc1013
			});
	}
	if constexpr (CURR_PROJ & CHEAT_ENG)
	{
		populateTestCases({
			tc1100, tc1101, tc1102, tc1103,
			tc1104, tc1105, tc1106, tc1107, tc1108,
			tc1109, tc1110, tc1111, tc1112
			});
	}
	if constexpr (CURR_PROJ & LOADER)
	{
		populateTestCases({ tc1200, tc1201 });
	}
}