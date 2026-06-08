#pragma once

#include "Constants.h"
#include <iostream>
#include <vector>
#include <string>
#include "Logger.h"

class SceneObject
{
public:
	SceneObject() = delete;
	SceneObject(const int x, const int y, const int width, const int height);

	void getPositionInScene(int& x, int& y) const;
	void getObjectSize(int& width, int& height) const;
	
	const std::vector<std::wstring>& getObjectBuffer() const;

	void setPositionInScene(const int x,const int y);
	void setObjectSize(const int width,const int height);

	virtual ~SceneObject();
protected:
	int posXInScene;
	int posYInScene;
	int objectWidth;
	int objectHeight;
	std::vector<std::wstring> objectBuffer;
};