#pragma once
#include <string>

// Reusable wrappers over the AntiCheat Logger bucket registry (AntiCheatLib).
namespace Steps { namespace Log
{
	bool RegisterThenGet(const std::string& name);      // register -> retrievable
	bool UnknownIsNull(const std::string& name);        // unregistered -> nullptr
	bool RegisterIsIdempotent(const std::string& name); // re-register keeps pointer
	bool ReadyFlagRoundTrip(const std::string& name);   // default off, settable
}}
