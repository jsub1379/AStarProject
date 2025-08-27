#include "Input.h"
#include <Windows.h>

Input* Input::instance = nullptr;

Input::Input()
{
    instance = this;
}

bool Input::GetKey(int keyCode)//눌려있을때
{
    return keyStates[keyCode].isKeyDown;
}

bool Input::GetKeyDown(int keyCode)//누를때
{
    return !keyStates[keyCode].previousKeyDown && keyStates[keyCode].isKeyDown;
}

bool Input::GetKeyUp(int keyCode)//뗄 때
{
    return keyStates[keyCode].previousKeyDown && !keyStates[keyCode].isKeyDown;
}

Input& Input::Get() { return *instance; }

void Input::SavePreviousKeyStates()//키 정보 저장
{
    for (int ix = 0; ix < 255; ++ix)
    {
        keyStates[ix].previousKeyDown = keyStates[ix].isKeyDown;
    }
}

void Input::ProcessInput()
{//키 입력 확인
    for (int ix = 0; ix < 255; ++ix)
    {
        keyStates[ix].isKeyDown = GetAsyncKeyState(ix) & 0x8000;
    }
}


