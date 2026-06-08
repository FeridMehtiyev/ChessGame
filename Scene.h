#pragma once
#include "Constants.h"
#include "SceneObject.h"
#include "Terminal.h"
#include <vector>
#include "Logger.h"

class Scene
{
public:
	~Scene();
	void initializeScene();
	void updateScene();		
	void destroyScene();
	void addSceneObject(std::shared_ptr<SceneObject> object);

	const std::vector<std::wstring>& getBuffer() const { return sceneBuffer; }
	void printScene() const;

private:
	int sceneOffsetX;
	int sceneOffsetY;
	int sceneWidth;
	int sceneHeight;
	std::vector<std::shared_ptr<SceneObject>> sceneObjects;

	std::vector<std::wstring> sceneBuffer;
};

/*

   a           















*/