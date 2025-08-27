#pragma once
#include "../Math/Color.h"

#include <Windows.h>

namespace Utils
{
	inline HANDLE GetConsoleHandle() { return GetStdHandle(STD_OUTPUT_HANDLE); }

	inline void SetConsolePosition(COORD coord)
	{
		static HANDLE handle = GetConsoleHandle();
		SetConsoleCursorPosition(handle, coord);
	}

	inline void SetConsolePosition() {}//todo: 이자라에 원래 vector 들어가기 때문에 만들어야함

	inline void SetConsoleTextColor(WORD color)
	{
		static HANDLE handle = GetConsoleHandle();
		SetConsoleTextAttribute(handle, color);
	}

	inline void SetConsoleTextColor(Color color) { SetConsoleTextColor(static_cast<WORD>(color)); }

}