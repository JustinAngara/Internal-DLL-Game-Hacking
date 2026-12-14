#pragma once
#include "../Suite/Suite.h"

// Cross-service suite: ProcessHooker techniques tested against AntiCheat
// detectors. Needs both services present.
class Integration : public Suite
{
public:
	Integration() : Suite("Integration", 3) { setup(); }
	void setup() override;
private:

};
