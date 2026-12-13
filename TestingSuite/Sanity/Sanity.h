#pragma once
#include "../Suite/Suite.h"

class Sanity : public Suite
{
public:
	Sanity() : Suite("Sanity", 0) {}
protected:
	void PopulateTestFuncs() override;
private:

};