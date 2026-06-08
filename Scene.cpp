#include "Scene.h"

Scene::~Scene() {
	destroyScene();
}

void Scene::initializeScene() {
	sceneOffsetX = Constants::SCENE_OFFSET_X;
	sceneOffsetY = Constants::SCENE_OFFSET_Y;
	sceneHeight = Constants::SCENE_HEIGHT;
	sceneWidth = Constants::SCENE_WIDTH;

	sceneBuffer = std::vector<std::wstring>(sceneHeight, std::wstring(sceneWidth, ' '));
	Logger::log(L"Scene initialized with width: " + std::to_wstring(sceneWidth) + L" and height: " + std::to_wstring(sceneHeight) + L".");
}

void Scene::destroyScene() {
	sceneObjects.clear();
	sceneBuffer.clear();
	Logger::logError(L"Scene destroyed.");
}


void Scene::addSceneObject(std::shared_ptr<SceneObject> object) {
	sceneObjects.push_back(std::move(object));
	Logger::log(L"Scene object added. Total objects in scene: " + std::to_wstring(sceneObjects.size()) + L".");
}

void Scene::printScene() const {
	for (int y = 0;y < sceneBuffer.size(); y++)
	{
		Terminal::CursorToPosition(sceneOffsetX, sceneOffsetY + y);
		for (int x = 0; x < sceneBuffer[y].length(); x++)
		{
			std::wcout << sceneBuffer[y][x];
		}
	}
}

void Scene::updateScene() {
	for (int i = 0; i < sceneObjects.size(); i++)
	{
		int xpos{}, ypos{}, width{}, height{};
		sceneObjects[i]->getPositionInScene(xpos, ypos);
		sceneObjects[i]->getObjectSize(width, height);
		auto objectBuffer = sceneObjects[i]->getObjectBuffer();
		for (int y = ypos, oy=0; y < ypos + height; y++, oy++)
		{
			for(int x=xpos, ox=0; x<xpos+width; x++, ox++)
			{
				if (ox < 0 || ox >= objectBuffer[0].length() || oy < 0 || oy >= objectBuffer.size())
				{
					Logger::logError(L"Scene object buffer out of bounds: object index " + std::to_wstring(i) + L", object buffer size (" + std::to_wstring(objectBuffer[0].length()) + L"x" + std::to_wstring(objectBuffer.size()) + L"), attempted access at (" + std::to_wstring(ox) + L"," + std::to_wstring(oy) + L").");
					continue;
				}

				if(x>=0 && x<sceneWidth && y>=0 && y<sceneHeight)
				{
					sceneBuffer[y][x] = objectBuffer[oy][ox];
				}
			}
		}
	}
}