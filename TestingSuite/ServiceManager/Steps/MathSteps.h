#pragma once

// Reusable exercises of the ProcessHooker SDK Vec3 math (header-only). Vec3 has
// no accessors, so these confirm the inline paths link and run without crashing.
// (Namespace is Steps::Vec to avoid shadowing the product's global Math namespace.)
namespace Steps { namespace Vec
{
	bool RunVec3Ops();     // ctor + + - * += -=
	bool RunNormalize();   // clamp path
	bool RunCalcAngle();   // angle calc
}}
