#include "Engine.h"
#include "../Utils/Utils.h"

//정적 변수 초기화
Engine* Engine::instance = nullptr;

BOOL WINAPI ConsoleMessageProcedure(DWORD CtrlType)
{
	//X 버튼을 눌러서 끌 경우 메모리 누수가 나지 Cleanup()을 호출
	if (CtrlType == CTRL_CLOSE_EVENT)
	{
		Engine::Get().CleanUp();
		return false;
	}
	//false 반환: 종료 후 기본 종료 경로 실행 true: 즉시 종료
	return false;
}

Engine::Engine()
{
	instance = this;

	CONSOLE_CURSOR_INFO info;
	info.bVisible = false; //콘솔 끄기
	info.dwSize = 1;//커서의 높이 (0~100)
	
	//커서 설정
	//STD_OUTPUT_HANDLE: 표준 출력 핸들
	//info: 위의 설정을 가져옴
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
	
	
	//제어 이벤트 (창의 X 누르기, ctrl_c 등) 처리
	SetConsoleCtrlHandler(ConsoleMessageProcedure, TRUE);

}

Engine::~Engine()
{
	CleanUp();
}

void Engine::Run()
{
	LARGE_INTEGER currentTime;
	LARGE_INTEGER previousTime;
	QueryPerformanceCounter(&currentTime);//1초에 증가하는 카운터 수
	previousTime = currentTime;

	LARGE_INTEGER frequency;
	QueryPerformanceFrequency(&frequency);//현재 카운터

	float targetFrameRate = 0.0f;
	//기본 프레임을 60fps (0으로 설정한 경우), 이외의 경우는 설정값으로 설정
	if (settings.framerate == 0.0f)
		targetFrameRate = 60.f;
	else
		targetFrameRate = settings.framerate;

	float oneFrameTIme = 1.0f / targetFrameRate;

	//GameLoop
	while (true)
	{
		//엔진 종료인 경우 종료
		if (isQuit) break;
		
		// 프레임 시간 계산.
		// (현재 시간 - 이전 시간) / 주파수 = 초단위.
		QueryPerformanceCounter(&currentTime);
		float deltaTime = (currentTime.QuadPart - previousTime.QuadPart) / (float)frequency.QuadPart;

		input.ProcessInput();

		//프레임 크기 고정
		if (deltaTime >= oneFrameTIme)
		{
			BeginPlay();
			Tick(deltaTime);
			Render();

			previousTime = currentTime;

			input.SavePreviousKeyStates();

			// 정리(텍스트 색상 원래대로 돌려놓기).
			Utils::SetConsoleTextColor (FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);
		}


	}
}

void Engine::AddLevel(Level* newLevel)
{
	if (mainLevel)
	{
		delete mainLevel;
	}
	mainLevel = newLevel;
}

void Engine::CleanUp()
{
	SafeDelete(mainLevel);
}

void Engine::Quit() { isQuit = true; }

Engine& Engine::Get() { return *instance; }

void Engine::BeginPlay()
{
	if (mainLevel)
	{
		mainLevel->BeginPlay();
	}
}

void Engine::Tick(float deltaTime)
{
	if (mainLevel)
	{
		mainLevel->Tick(deltaTime);
	}
}

void Engine::Render()
{
	Utils::SetConsoleTextColor(FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);
	if (mainLevel)
	{
		mainLevel->Render();
	}
}

