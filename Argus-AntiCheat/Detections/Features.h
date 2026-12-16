#pragma once
#include <string>
#include <vector>
#include "../Vars.h"

class Feature
{
public:
	Feature(const std::string& n = "name me", const std::string& d = "give me a desc", bool f = false)
		  : m_name(n), m_desc(d), m_isFlagged(f) { }

public:
	void setName(const std::string& n) { m_name = n; }
	void setDesc(const std::string& d) { m_desc = d; }
	void setFlag(bool f)               { m_isFlagged = f; }
public:
	const std::string& getName() { return m_name; }
	const std::string& getDesc() { return m_desc; }
	bool               getFlag() { return m_isFlagged; }

public:
	void callCheckForDetection() // basically anytime you do ts you run it idrk how to explain
	{ 
		if (m_func())
		{
			setFlag(true);
			return;
		}
		setFlag(false);
	} 
private:
	// name, desc, isFlagged
	std::string m_name;
	std::string m_desc;
	bool        m_isFlagged = false;
	TestDetFunc m_func      = nullptr;   // guard: callCheckForDetection must not call an uninitialized pointer

};

