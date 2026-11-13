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

// Level data types (SurfaceType, GeometryDefinition, ...) and the .ssf reader/writer
// are shared with the simpleplatformer game - see SimpleLevelFile.h
#include "SimpleLevelFile.h"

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