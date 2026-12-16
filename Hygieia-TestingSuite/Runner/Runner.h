#pragma once
#include "../Suite/Suite.h"
#include <iostream>

namespace Runner
{

	// Runs every suite and reports; returns the total number of FAILED test cases
	// (0 == all green), so callers / CI can key the process exit code off it.
	int Run(bool interactive = true);

}