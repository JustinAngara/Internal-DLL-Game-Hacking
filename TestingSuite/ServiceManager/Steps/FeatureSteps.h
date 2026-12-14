#pragma once

// Reusable exercises of the AntiCheat Feature / Detections module (AntiCheatLib).
namespace Steps { namespace Feature
{
	bool DefaultIsUnflagged();   // default Feature: unflagged, default name
	bool SettersRoundTrip();     // set name/desc/flag, read back
	bool FlagToggles();          // false -> true -> false
	bool PopulateAddsTwo();      // Detections::PopulateFeatures adds 2, 2nd flagged
}}
