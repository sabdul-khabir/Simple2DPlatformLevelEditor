#pragma once
// Include all GLM core / GLSL features
#include <glm/glm.hpp> // vec2, vec3, mat4, radians

// Include all GLM extensions
#include <glm/ext.hpp> // perspective, translate, rotate

// Relative drawing start co-ordinates
enum GeometryDrawStart { Default, TopLeft, Center, Assigned };

// A transformation point
enum GeometryTransformPoint
{
	PointCenter, PointTopLeft, PointTopRight, PointBottomLeft, PointBottomRight
};


class SimpleGeometry
{

public:
	void SetTransform(glm::mat4);
	glm::mat4 Scale(float x, float y, GeometryTransformPoint point);
	glm::mat4 Skew(float x, float y, GeometryTransformPoint point);
	glm::mat4 Rotate(float angle, GeometryTransformPoint point);
	glm::mat4 Move(int x, int y);


	// Make sure tiles render aligned to geometry shape
	void SetAutoAdjustBrushTransform(bool auto_adjust);

	D2D1_RECT_F GetBounds(glm::mat4 d = glm::mat4(1.0f));
	bool ContainsPoint(int x, int y);
	void Fill(void);
};