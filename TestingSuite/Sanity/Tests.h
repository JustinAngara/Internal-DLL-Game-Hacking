#pragma once
#include "../Shared/Data.h"
#include <iostream>
// [0,999] is reserved for SANITY


bool tc0()
{
	std::cout << "ran sanity 0\n";
	return false;
}

bool tc1()
{
	std::cout << "ran sanity 1\n";
	return true;
}
bool tc2()
{
	std::cout << "ran sanity 2\n";
	return true;
}
