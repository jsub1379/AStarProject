#pragma once
#include "../../Engine/Core/Engine.h"

class Level;
class System :public Engine
{
public:
	System();
	~System();

private:
	static System* instance;
};