#include "Sanity.h"
#include "Tests.h"

void Sanity::setup()
{
	if constexpr (CURR_PROJ & ANTI_CHEAT)
	{
		populateTestCases({
			tc0,  tc1,  tc2,  tc3,  tc4,
			tc5,  tc6,  tc7,
			tc8,  tc9,  tc10, tc11,
			tc12, tc13, tc14, tc15, tc16, tc17, tc18,
			tc19, tc20, tc21, tc22
			});
	}
	if constexpr (CURR_PROJ & CHEAT_ENG)
	{
		populateTestCases({
			tc100, tc101, tc102, tc103,
			tc104, tc105, tc106, tc107, tc108, tc109,
			tc110, tc111, tc112, tc113, tc114,
			tc115, tc116, tc117
			});
	}
	if constexpr (CURR_PROJ & LOADER)
	{
		populateTestCases({ tc200, tc201, tc202, tc203 });
	}
}