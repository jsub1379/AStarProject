#include "AStarShowLevel.h"
#include "../../Engine/Math/Vector2.h"
#include "../Actor/Wall.h"
#include "../Actor/Ground.h"
#include "../Actor/Obstacle.h"

#include <iostream>

AStarShowLevel::AStarShowLevel()
{
	loadMap("testmap.txt");
}

//맵 읽기 + Actor 호출
void AStarShowLevel::loadMap(const char* filename)
{
	// 최종 애셋 경로 완성.
	char filepath[256] = { };
	sprintf_s(filepath, 256, "../Assets/%s", filename);
	
	FILE* file = nullptr;
	fopen_s(&file, filepath, "rt");

	// 예외처리.
	if (file == nullptr)
	{
		std::cout << "맵 파일 읽기 실패: " << filepath << "\n";
		//__debugbreak();
		return;
	}

	// 파싱(Parcing, 해석).
	fseek(file, 0, SEEK_END);
	size_t fileSize = ftell(file);
	rewind(file);

	// 확인한 파일 크기를 활용해 버퍼 할당.
	char* buffer = new char[fileSize + 1];
	//buffer[fileSize] = '\0';
	memset(buffer, 0, fileSize + 1);
	size_t readSize = fread(buffer, sizeof(char), fileSize, file);


	// 배열 순회를 위한 인덱스 변수.
	int index = 0;

	// 문자열 길이 값.
	int size = (int)readSize;

	// x, y 좌표.
	Vector2 position;

	// 문자 배열 순회.
	while (index < size)
	{
		// 맵 문자 확인.
		char mapCharacter = buffer[index];
		++index;

		// 개행 문자 처리.
		if (mapCharacter == '\n')
		{
			// 다음 줄로 넘기면서, x 좌표 초기화.
			++position.y;
			position.x = 0;

			// 테스트용도. 나중에 삭제해야함.
			//std::cout << "\n";
			continue;
		}

		// 각 문자 별로 처리.
		switch (mapCharacter)
		{
		case '@':
			AddActor(new Wall(position));
			break;
		case ':':
			AddActor(new Ground(position));
			break;
		case '#':
			AddActor(new Obstacle(position));
		}

		// x 좌표 증가 처리.
		++position.x;
	}

	// 버퍼 해제.
	delete[] buffer;

	// 파일 닫기.
	fclose(file);
}