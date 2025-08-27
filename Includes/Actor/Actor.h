#pragma once
#include "../Core/Core.h"
#include "../Core/RTTI.h"
#include "../Math/Vector2.h"
#include "../Math/Color.h"

class Level;
class Engine_API Actor :public RTTI
{
	friend class Level;
	RTTI_DECLARATIONS(Actor,RTTI)

public:
	Actor(const char image = ' ', Color color = Color::White, const Vector2& position = Vector2::Zero);
	virtual ~Actor();

	virtual void BeginPlay();//객체 주기에 1번만 호출

	virtual void Tick(float deltaTime);//프레임 마다 호출

	virtual void Render();

	inline bool HasBeganPlay() const { return hasBeganPlay; }

	// 위치 설정/값 읽는 함수.
	void SetPosition(const Vector2& newPosition);
	Vector2 Position() const;

	//방향 설정/값 읽는 함수
	void SetDirection(const Vector2& newDirection);
	Vector2 Direction() const;

	// Sorting Order 설정.
	void SetSortingOrder(unsigned int sortingOrder);

	// 오너십 설정.
	void SetOwner(Level* newOwner);
	Level* GetOwner();


	// 객체 삭제 함수.
	void Destroy();

	// 게임 종료 요청 함수.
	void QuitGame();

protected:
	Vector2 position;
	Vector2 direction;
	char image = ' ';
	int width = 0;
	Color color;
	bool hasBeganPlay = false;
	unsigned int sortingOrder = 0;
	bool isActive = true;
	bool isExpired = false;
	Level* owner = nullptr;
};