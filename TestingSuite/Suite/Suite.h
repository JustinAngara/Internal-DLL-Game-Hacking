#pragma once
#include <string>
#include <vector>


using TestFunc = bool(*)();

// Sanity, Smoke, and Regression should be able to derived from this class
class Suite
{
public: // constructors, getters, setters
	virtual ~Suite() = default;
	
	std::string getName() { return m_name; }
	int getPriority()     { return m_priority; }

protected: // logistical setups
	virtual void PopulateTestFuncs() = 0;
	void setPriority(int p)     { m_priority = p; }
	void setName(std::string n) { m_name = n; }

private: // logistics
	std::string m_name;
	int         m_priority;
	bool        m_shouldRun;
	
private: // pure testing analysis
	std::vector<TestFunc> m_testFuncs;
	int m_failures;
	int m_passed;
	int m_numOfTests;

};