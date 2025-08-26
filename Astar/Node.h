#pragma once

#include <iostream>
struct Position
{
	Position(int x = 0, int y = 0) :x(x), y(y) {}

	bool operator==(const Position& other)
	{
		return x == other.x && y == other.y;
	}
	inline int getX() const { return x; }
	inline int getY() const { return y; }
	inline void setX(int x) { this->x = x; }
	inline void setY(int y) { this->y = y; }

private:
	int x = 0;
	int y = 0;
};

class Node
{
public:
	Node(int x, int y, Node* parentNode = nullptr) : position(x, y), parent(parentNode) {}
	inline float getgCost() const { return gCost; }
	inline float gethCost() const { return hCost; }
	inline float getfCost() const { return fCost; }
	inline void setgCost(float gCost) { this->gCost = gCost; }
	inline void sethCost(float gCost) { this->hCost = hCost; }
	inline void setfCost(float gCost) { this->fCost = fCost; }

	Position operator-(const Node& other)
	{
		return Position(
			position.getX() - other.position.getX(),
			position.getY() - other.position.getY()
		);
	}

	bool operator==(const Node& other) const
	{
		return position.getX() == other.position.getX()
			&& position.getY() == other.position.getY();
	}
	Position position;
	Node* parent = nullptr;
private:
	float gCost = 0.0f;
	float hCost = 0.0f;
	float fCost = 0.0f;
};