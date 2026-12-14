#include "MathSteps.h"
#include "../../../CheatCodeBase/src/sdk/Math/Math.h"

bool Steps::Vec::RunVec3Ops()
{
	::Math::Vec3 a{ 1.0f, 2.0f, 3.0f }, b{ 4.0f, 5.0f, 6.0f };
	::Math::Vec3 sum = a + b, diff = a - b, scl = a * 2.0f;
	a += b; a -= b;
	(void)sum; (void)diff; (void)scl;
	return true;
}

bool Steps::Vec::RunNormalize()
{
	::Math::Vec3 v{ 275.0f, 95.0f, 0.0f };
	v.Normalize();
	return true;
}

bool Steps::Vec::RunCalcAngle()
{
	::Math::Vec3 v{}, src{ 0.0f, 0.0f, 0.0f }, dst{ 10.0f, 10.0f, 0.0f };
	::Math::Vec3 angle = v.CalcAngle(src, dst);
	(void)angle;
	return true;
}
