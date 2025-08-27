#include "System.h"
#include "../../Astar/Level/AStarShowLevel.h"

System* System::instance = nullptr;

System::System()
{
	instance = this;

	AddLevel(new AStarShowLevel());

}

System::~System()
{
	CleanUp();
}
