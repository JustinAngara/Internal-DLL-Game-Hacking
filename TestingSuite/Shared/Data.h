#pragma once
#include <string>
#include <iostream>

// Psuedo Test Cases
inline bool test_setup_failure() 
{
	std::cout << "SETUP FAILURE\n SETUP FAILURE\n SETUP FAILURE\n";
	return false; 
}

inline bool test1() { return true; }
inline bool test2() { return false; }


// Elements for the test case data
using TestFunc = bool(*)();
struct TestCase
{
	TestFunc tc         = test_setup_failure;
	std::string name    = "default name";
	std::string message = "default message";
	bool isRan          = false;
	bool isPassed       = false;

	inline void Run() { isRan = true; isPassed = tc(); }
};


extern TestCase test_ex_1;   
extern TestCase test_ex_2;
extern TestCase test_ex_3;