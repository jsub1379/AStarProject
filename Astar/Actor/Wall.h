#pragma once

#include "../../Engine/Actor/Actor.h"

class Wall : public Actor
{
	RTTI_DECLARATIONS(Wall, Actor)

public:
	Wall(const Vector2& position);
};