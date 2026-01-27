// Data structures that are shared between the game code and the level editor
// Written by Katy Coe
// (c) Katy Coe 2013
// No unauthorized copying or re-distribution
// www.djkaty.com

#ifndef __SHARED_PLATFORM_CODE_INCLUDED_
#define __SHARED_PLATFORM_CODE_INCLUDED_

#include "SimpleRender.h"
#include "SimpleAnimation.h"
#include <map>
#include <vector>

// Surface types
const int SurfaceTypes = 5;

enum class SurfaceType {
	None = -1,
	Normal = 0,

	Frictionless = 1,
	Sticky = 2,
	Ladder = 3,
	JumpThrough = 4
} ;

constexpr  const char* surfaceTypeToString(const SurfaceType surfType) {
	switch (surfType) {
	case SurfaceType::None: return "None";
	case SurfaceType::Normal:   return "Normal";
	case SurfaceType::Frictionless:  return "Frictionless";
	case SurfaceType::Sticky: return "Sticky";
	case SurfaceType::Ladder:   return "Ladder";
	case SurfaceType::JumpThrough:  return "JumpThrough";
	default:           return "???"; // Handle unrecognized values
	}
}
// Geometry types
typedef enum { GT_Rectangle, GT_Freeform } GeometryType;

// Movement types
typedef enum {
	MT_Unknown = 0,
	MT_Linear = 1,
	MT_Cosine = 2,
	MT_Sine = 3
} MovementType;


// This structure allows us to quickly define the layout of each landscape object
typedef struct _GeometryDefinition {
	
	// Settings for rectangle geometry
	int width;
	int height;

	// Geometry type
	GeometryType shape;

	// Geometry transforms
	float scaleX;
	float scaleY;
	GeometryTransformPoint scalePoint;
	float skewAngleX;
	float skewAngleY;
	GeometryTransformPoint skewPoint;
	float rotAngle;//degrees
	GeometryTransformPoint rotPoint;

	// Geometry location
	int topLeftX;
	int topLeftY;

	// Surface type
	SurfaceType surface;

	// Moving geometry
	bool moving;

	// Movement function
	MovementType moveFuncX, moveFuncY;

	// Movement parameters
	int moveIntervalX, moveIntervalY;
	double moveBaseX, moveBaseY;
	double moveAmplitudeX, moveAmplitudeY;
	double moveCropLowerX, moveCropLowerY;
	double moveCropUpperX, moveCropUpperY;
	SimpleAnimation::CycleType moveCycleTypeX, moveCycleTypeY;
	std::vector<DefPointF> in_points;//initial points around the origin before any translation,skewing,scaling,rotation
	std::vector<DefPoint> out_points;//final world position

	void Reset(void)
	{
		width = height = 0;
		shape = GeometryType::GT_Rectangle;
		scaleX = scaleY = 1.0f;
		scalePoint = GeometryTransformPoint::PointTopLeft;
		skewAngleX = skewAngleY = 0.0f;
		skewPoint = GeometryTransformPoint::PointTopLeft;
		rotAngle = 0.0f;
		rotPoint = GeometryTransformPoint::PointTopLeft;
		topLeftX = topLeftY = 0;
		surface = SurfaceType::None;
		moving = false;
		moveFuncX = moveFuncY = MovementType::MT_Unknown;
		moveIntervalX = moveIntervalY = 0;
		moveBaseX = moveBaseY = 0.0;
		moveAmplitudeX = moveAmplitudeY = 0.0;
		moveCropLowerX = moveCropLowerY = 0.0;
		moveCropUpperX = moveCropUpperY = 0.0;
		moveCycleTypeX = moveCycleTypeY = SimpleAnimation::CycleType::Clamp;
	}
private:


} GeometryDefinition;


// Shared code
class SharedTools
{

public:
	SharedTools() {}

	// Create Direct2D geometry from GeometryDefinition description
	SimpleGeometry CreateGeometry(const GeometryDefinition &obj);
	SimpleGeometry MakeRectangleGeometry(int x, int y, int width, int height);
};

#endif