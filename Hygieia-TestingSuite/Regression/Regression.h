#pragma once
#include "../Suite/Suite.h"

class Regression : public Suite
{
public:
	Regression() : Suite("Regression", 2) { setup(); }
	void setup() override;
private:

};