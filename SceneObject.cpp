#include "SceneObject.h"

SceneObject::SceneObject(const int x, const int y, const int width, const int height)
{
	posXInScene = x;
	posYInScene = y;
	objectWidth = width;
	objectHeight = height;
	objectBuffer = std::vector<std::wstring>(height, std::wstring(width, L' '));
}

void SceneObject::setPositionInScene(const int x,const int y)
{
	posXInScene = x;
	posYInScene = y;
}

void SceneObject::setObjectSize(const int width,const int height)
{
	objectWidth = width;
	objectHeight = height;
}

void SceneObject::getPositionInScene(int& x, int& y) const
{
	x = posXInScene;
	y = posYInScene;
}

void SceneObject::getObjectSize(int& width, int& height) const
{
	width = objectWidth;
	height = objectHeight;
}

const std::vector<std::wstring>& SceneObject::getObjectBuffer() const
{
	return objectBuffer;
}

SceneObject::~SceneObject() {
	objectBuffer.clear();
	Logger::log(L"SceneObject destroyed.");
}