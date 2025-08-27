#pragma once

#include "../../Engine/Level/Level.h"
#include "../../Engine/Core/RTTI.h"
#include "../../Engine/Core/Engine.h"

class AStarShowLevel :public Level
{
	RTTI_DECLARATIONS(AStarShowLevel, Level)
public:
	AStarShowLevel();


private:
	void loadMap(const char* filename);



};