#pragma once
#include <string>
#include <vector>
#include "../Shared/Data.h"
#include "../Shared/Macros.h"
#include "../ServiceManager/ServiceManager.h"
// Sanity, Smoke, and Regression should be able to derived from this class
class Suite
{
public: // constructors, getters, setters
	Suite(std::string n = "init me", int p = -1)
		: m_name(n), m_priority(p){}

	virtual ~Suite() = default;
	void printAnalysis();
	
	std::string getName() { return m_name; }
	int getPriority()     { return m_priority; }
	
	void runSuite() 
	{ for (auto& e : m_testField) e.Run(); }

protected: // logistical setups
	Suite() = default;
	virtual void Setup() = 0;
	
	void setPriority(int p)     { m_priority = p; }
	void setName(std::string n) { m_name = n; }

	void populateTestCases(std::initializer_list<TestCase> list) 
	{ for (auto& e : list) m_testField.push_back(e); }

	
private: // logistics
	std::string m_name;
	int         m_priority;
	bool        m_shouldRun;
	
private: // pure testing analysis
	int m_failures;
	int m_passed;
	int m_numOfTests;
	std::vector<TestCase> m_testField;

};