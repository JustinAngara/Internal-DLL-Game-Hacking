#include "FeatureSteps.h"
#include "../../../AntiCheatTester/Detections/Features.h"
#include "../../../AntiCheatTester/Detections/Detections.h"

bool Steps::Feature::DefaultIsUnflagged()
{
	::Feature f;
	return !f.getFlag() && f.getName() == "name me";
}

bool Steps::Feature::SettersRoundTrip()
{
	::Feature f;
	f.setName("x"); f.setDesc("y"); f.setFlag(true);
	return f.getName() == "x" && f.getDesc() == "y" && f.getFlag();
}

bool Steps::Feature::FlagToggles()
{
	::Feature f;
	if (f.getFlag()) return false;
	f.setFlag(true);  if (!f.getFlag()) return false;
	f.setFlag(false); return !f.getFlag();
}

bool Steps::Feature::PopulateAddsTwo()
{
	Detections::g_features.clear();
	Detections::PopulateFeatures();
	const bool ok = Detections::g_features.size() == 2
		&& !Detections::g_features[0].getFlag()
		&&  Detections::g_features[1].getFlag();
	Detections::g_features.clear();
	return ok;
}
