#include "SimpleAnimation.h"
#include <algorithm>

double SimpleAnimation::GetAnimPos()
{
	double animPc = static_cast<double>(GetTickCount() - startTime) / intervalMs;

	if (cycleType == Repeat)
		animPc -= static_cast<int>(animPc);

	else if (cycleType == Clamp)
		animPc = min(animPc, 1.0);

	else if (cycleType == Reverse)
	{
		bool reverseSection = (static_cast<int>(animPc) % 2 == 1);
		animPc -= static_cast<int>(animPc);
		if (reverseSection)
			animPc = 1 - animPc;
	}

	return animPc;
}