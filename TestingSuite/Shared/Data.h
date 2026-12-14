#pragma once
#include <string>
#include <iostream>

bool test_setup_failure() 
{
	std::cout << "SETUP FAILURE\n SETUP FAILURE\n SETUP FAILURE\n";
	return false; 
}

using TestFunc = bool(*)();
struct TestCase
{
	TestFunc tc         = test_setup_failure;
	std::string name    = "default name";
	std::string message = "default message";
	bool isPassed       = false;

	void Run();
};

bool test1() { return true; }
bool test2() { return false; }


TestCase test_ex_1;
TestCase test_ex_2{ test1 };
TestCase test_ex_3{ test2 };