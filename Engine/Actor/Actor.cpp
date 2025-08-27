#include "Actor.h"
#include "../Utils/Utils.h"
#include "../Core/Engine.h"
#include "../Level/Level.h"
#include <Windows.h>
#include <iostream>

Actor::Actor(const char image, Color color, const Vector2& position)
	: image(image), color(color), position(position)
{
}

Actor::~Actor()
{
}

// 객체 생애주기(Lifetime)에 1번만 호출됨 (초기화 목적).
void Actor::BeginPlay()
{
	hasBeganPlay = true;
}

// 프레임 마다 호출 (반복성 작업/지속성이 필요한 작업).
void Actor::Tick(float deltaTime)
{
}

// 그리기 함수.
void Actor::Render()
{

	// 커서 위치 값 생성.
	COORD coord;
	coord.X = (short)position.x;
	coord.Y = (short)position.y;

	// 커서 이동.
	Utils::SetConsolePosition(coord);

	// 색상 설정.
	Utils::SetConsoleTextColor(static_cast<WORD>(color));

	// 그리기.
	std::cout << image;
}

void Actor::SetPosition(const Vector2& newPosition)
{
	//static HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);

	// 커서 위치 값 생성.
	COORD coord;
	coord.X = (short)position.x;
	coord.Y = (short)position.y;

	// 커서 이동.
	Utils::SetConsolePosition(coord);

	std::cout << ' ';
	position = newPosition;
}

Vector2 Actor::Position() const
{
	return position;
}

void Actor::SetSortingOrder(unsigned int sortingOrder)
{
	this->sortingOrder = sortingOrder;
}

void Actor::SetOwner(Level* newOwner)
{
	owner = newOwner;
}

Level* Actor::GetOwner()
{
	return owner;
}

//void Actor::Destroy()
//{
//	// 중복 삭제 방지 처리.
//	if (isExpired)
//	{
//		return;
//	}
//
//	// 삭제 요청 되었다고 설정.
//	isExpired = true;
//
//	// 레벨에 삭제 요청.
//	owner->DestroyActor(this);
//}

void Actor::QuitGame()
{
	Engine::Get().Quit();
}