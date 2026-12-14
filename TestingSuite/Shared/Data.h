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
//
// Each case is a small SDET spec:
//   name     - short identifier (shown in the results table)
//   message  - one-line summary (shown in the results table)
//   steps    - the procedure the test performs, written out
//   expected - the final expected result the steps are asserted against
using TestFunc = bool(*)();
struct TestCase
{
	TestFunc tc         = test_setup_failure;
	std::string name    = "default name";
	std::string message = "default message";
	std::string steps    = "";
	std::string expected = "";
	bool isRan          = false;
	bool isPassed       = false;

	inline void Run() { isRan = true; isPassed = tc(); }
};


extern TestCase test_ex_1;   
extern TestCase test_ex_2;
extern TestCase test_ex_3;