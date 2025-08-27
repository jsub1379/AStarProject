#pragma once

#include "Core.h"

//키 입력받을 때 사용
class Engine_API Input
{
	friend class Engine;

	struct KeyState
	{
		bool isKeyDown = false;//현재 프레임에 키가 눌렸는지
		bool previousKeyDown = false;//이전 프레임에 키가 눌렸는지
	};

public:
	Input();

	bool GetKey(int keyCode);
	bool GetKeyDown(int keyCode);
	bool GetKeyUp(int keyCode);

	static Input& Get();

private:
	void SavePreviousKeyStates();
	void ProcessInput();

private:
	KeyState keyStates[256] = {};
	static Input* instance;

};