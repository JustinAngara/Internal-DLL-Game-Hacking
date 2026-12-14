#include "Integration.h"
#include "Tests.h"

void Integration::setup()
{
	// these tests pit the cheat against the anti-cheat, so both must be built in
	if constexpr ((CURR_PROJ & ANTI_CHEAT) && (CURR_PROJ & CHEAT_ENG))
	{
		populateTestCases({ tc3000, tc3001, tc3002, tc3003 });
	}
}
