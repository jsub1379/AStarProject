#pragma once
#include "Core.h"
#include "Input.h"
#include "../Level/Level.h"
#include <WIndows.h>
struct EngineSettings
{
	float framerate = 0.0f;
};

class Engine_API Engine
{
public:
	Engine();
	virtual ~Engine();

	void Run();

	virtual void CleanUp();

	void AddLevel(Level* level);

	void Quit();

	static Engine& Get();

private:
	void BeginPlay();
	void Tick(float deltaTime = 0.0f);
	void Render();

protected:
	bool isQuit = false;
	Level* mainLevel = nullptr;
	Input input;
	EngineSettings settings;
	static Engine* instance;

};