#pragma once
#include <string>
#include <vector>
#include "../Shared/Data.h"
#include "../ServiceManager/ServiceManager.h"
// Sanity, Smoke, and Regression should be able to derived from this class
class Suite
{
public: // constructors, getters, setters
	Suite(const std::string& n = "NAME ME PLEASE!!!", int p = -1, int nt = -1)
		: m_name(n), m_priority(p), m_numOfTests(nt), m_shouldRun(true), m_failures(0), m_passed(0) {
	}
	virtual ~Suite() = default;
	
	virtual void setup() = 0;
	
	void printAnalysis();
	void saveAnalysis();

	const std::string& getName() { return m_name; }
	int getPriority()     { return m_priority; }

	// read-only view of this suite's cases (with their run results), for the
	// interactive viewer and any other reporting consumer
	const std::vector<TestCase>& getCases() const { return m_testField; }

	void runSuite() { for (auto& e : m_testField) { e.Run(); saveAnalysis(); } }

protected: // logistical setups
	
	void setPriority(int p)     { m_priority = p; }
	void setName(const std::string& n) { m_name = n; }

	void populateTestCases(std::initializer_list<TestCase> list) 
	{ for (auto& e : list) m_testField.push_back(e); }

	
private: // logistics
	std::string m_name;
	int         m_priority;
	bool        m_shouldRun;
	std::string m_analysisOutput{ "NOT_ANALYZED_YET" };

private: // pure testing analysis
	int m_failures;
	int m_passed;
	int m_numOfTests;
	std::vector<TestCase> m_testField;

	void doAnalysis(); // internal step to build analysis
	std::string buildAnalysis(bool useColor);

};