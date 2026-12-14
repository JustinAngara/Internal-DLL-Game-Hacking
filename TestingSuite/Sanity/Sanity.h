#pragma once
#include "../Suite/Suite.h"

class Sanity : public Suite
{
public:
	Sanity() : Suite("Sanity", 0) { setup(); }
	void setup() override;
private:

};