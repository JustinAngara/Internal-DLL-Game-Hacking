#pragma once
#include <string>
#include <iostream>
#include <vector>
#include <cctype>

// Split a "1) ... 2) ... 3) ..." steps string into one entry per numbered step.
// Text with no numbered markers comes back as a single entry.
inline std::vector<std::string> SplitSteps(const std::string& s)
{
	auto trim = [](const std::string& t)
	{
		size_t a = t.find_first_not_of(" \t");
		size_t b = t.find_last_not_of(" \t");
		return (a == std::string::npos) ? std::string() : t.substr(a, b - a + 1);
	};

	std::vector<std::string> out;
	size_t start = 0;
	for (size_t i = 1; i < s.size(); ++i)
	{
		// a new step begins at "<space><digits>)"
		if (s[i - 1] == ' ' && std::isdigit((unsigned char)s[i]))
		{
			size_t j = i;
			while (j < s.size() && std::isdigit((unsigned char)s[j])) ++j;
			if (j < s.size() && s[j] == ')')
			{
				std::string piece = trim(s.substr(start, (i - 1) - start));
				if (!piece.empty()) out.push_back(piece);
				start = i;
			}
		}
	}
	std::string last = trim(s.substr(start));
	if (!last.empty()) out.push_back(last);
	if (out.empty()) out.push_back("");
	return out;
}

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