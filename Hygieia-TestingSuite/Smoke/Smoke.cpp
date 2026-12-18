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
			tc1012, tc1013,
			tc1014, tc1015, tc1016, tc1017,  // detection scenarios (folded from Integration/E2E)
			tc1018                           // e2e: real inline hook repatched by the anti-cheat sweep
			});
	}
	if constexpr (CURR_PROJ & CHEAT_ENG)
	{
		populateTestCases({
			tc1100, tc1101, tc1102, tc1103,
			tc1104, tc1105, tc1106, tc1107, tc1108,
			tc1109, tc1110, tc1111, tc1112,
			tc1113, tc1114,                    // injection journeys (CreateRemoteThread)
			tc1115, tc1116,                    // injection journeys via the REAL loader
			tc1117, tc1118,                    // REAL-BINARY e2e (actual exes/dll)
			tc1119, tc1120, tc1121, tc1122, tc1123  // real loader, one per injection method
			});
	}
	if constexpr (CURR_PROJ & LOADER)
	{
		populateTestCases({ tc1200, tc1201, tc1202 });
	}
}