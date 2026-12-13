#pragma once
#include "../Suite/Suite.h"

class Smoke : public Suite
{
public:
	Smoke() : Suite("Smoke", 1) {}
protected:
	void PopulateTestFuncs() override;
private:
};