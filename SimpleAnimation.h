#pragma once
#include "framework.h"
#include "SimpleLevelFile.h"

typedef double(*Simple2DAnimFunc)(double);
// Type required by animation functions
// Animation functions should return a value between -1 and 1
// which is multiplied by intervalMs and added to base to get the final result
//typedef std::function<double(double)> Simple2DAnimFunc;

class SimpleAnimation
{
public:

	// Same type as GeometryDefinition::moveCycleTypeX/Y (shared level format)
	using CycleType = ::CycleType;
	static constexpr CycleType Repeat = CycleType::Repeat;
	static constexpr CycleType Clamp = CycleType::Clamp;
	static constexpr CycleType Reverse = CycleType::Reverse;

	double amplitude;
	int intervalMs;
	int startTime;
	double base;
	bool paused;
	CycleType cycleType;
	Simple2DAnimFunc animFunc;

	SimpleAnimation(Simple2DAnimFunc func, int interval, double amp, double b, CycleType ct, bool startPaused)
		: animFunc(func), amplitude(amp), intervalMs(interval), base(b), cycleType(ct), paused(startPaused)
	{
		Reset();
	}

	void Reset()
	{
		startTime = GetTickCount();
	}

	double GetAnimOffset()
	{
		return animFunc(GetAnimPos()) * amplitude + base;
	}

	double GetAnimPos();
};
