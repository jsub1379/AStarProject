#include "Astar.h"
#include "Node.h"
AStar::AStar()
{
}

AStar::~AStar()
{
    for (Node* node : openList) { SafeDelete(node); }
    openList.clear();

    for (Node* node : closedList) { SafeDelete(node); }
    closedList.clear();
}

std::vector<Node*> AStar::FindPath(Node* startNode, Node* goalNode, const std::vector<std::vector<int>>& grid)
{
    this->startNode = startNode;
    this->goalNode = goalNode;

    openList.emplace_back(startNode);

    std::vector<Direction> directions =
    {
        // 하상우좌 이동.
        { 0, 1, 1.0f }, { 0, -1, 1.0f }, { 1, 0, 1.0f }, { -1, 0, 1.0f },

        // 대각선 이동.
        { 1, 1, 1.414f }, { 1, -1, 1.414f }, { -1, 1, 1.414f }, { -1, -1, 1.414f },
    };

    //노드 방문
    while(!openList.empty())
    {
        //선형 탐색으로 가장 비용이 작은 노드 선택
        Node* lowestNode = openList[0];

        for (Node* node : openList)
        {
            if (node->getfCost() < lowestNode->getfCost())
            {
                lowestNode = node;
            }
        }

        Node* currentNode = lowestNode;

        //목표지점인 경우
        if (IsDestination(currentNode))
        {
            return ConstructPath(currentNode);
        }

        //닫힌 목록에 추가 (열린 목록에서 제거)
        for (int ix = 0; ix < (int)openList.size(); ++ix)
        {
            if (*openList[ix] == *currentNode)
            {
                openList.erase(openList.begin() + ix);
                break;

            }
        }

        //이미 방문했는지 여부 설정
        bool isNodeInList = false;

        for (Node* node : closedList)
        {
            if (*node == *currentNode)
            {
                isNodeInList = true;
                break;
            }
        }
        
        //이미 방문했으면 건너뛰기
        if (isNodeInList) { continue; }

        closedList.emplace_back(currentNode);

        //이웃노드 방문
        for (const Direction& direction : directions)
        {
            int newX = currentNode->position.getX() + direction.x;
            int newY = currentNode->position.getY() + direction.y;

            //그리드 밖이면 건너뛰기
            if (!IsInRange(newX, newY, grid)) { continue; }

            //장애물(값==1)이면 건너뛰도록 설정 
            if (grid[newY][newX] == 1) { continue; }

            float gCost = currentNode->getgCost() + direction.cost;

            //이미 방문했으면 무시
            if (HasVisited(newX, newY, gCost)) { continue; }

            //비용 계산 및 설정
            Node* neighborNode = new Node(newX, newY, currentNode);
            neighborNode->setgCost(currentNode->getgCost() + direction.cost);
            neighborNode->sethCost(CalculateHeuristic(neighborNode, goalNode));
            neighborNode->setfCost(neighborNode->getgCost() + neighborNode->gethCost());

            //이웃 노드가 열린 리스트에 있는지 확인
            Node* openListNode = nullptr;
            for (Node* node : openList)
            {
                if (*node == *neighborNode)
                {
                    openListNode = node;
                    break;
                }
            }

            //노드가 목록에 없거나 (nullptr) 더 비용이 낮으면 새 노드 추가
            if (openListNode == nullptr
                || openListNode->getgCost() > neighborNode->getgCost()
                || openListNode->getfCost() > neighborNode->getfCost()
                )
            {
                openList.emplace_back(neighborNode);
            }
            else
            {
                SafeDelete(neighborNode);
            }
        }
    }
    return std::vector<Node*>();
}

void AStar::DisplayGridWithPath(std::vector<std::vector<int>>& grid, const std::vector<Node*>& path)
{
    for (const Node* node : path)
    {
        //경로는 2
        grid[node->position.getY()][node->position.getX()] = 2;
    }

    for (int y = 0; y < grid.size(); ++y)
    {
        for (int x = 0; x < grid[0].size(); ++x)
        {
            if (grid[y][x] == 1) { std::cout << "1 "; }//장애물
            else if (grid[y][x] == 2) { std::cout << "* "; }//경로
            else if (grid[y][x] == 0) { std::cout << "0 "; }//빈칸

        }
        std::cout << "\n";
    }
}

std::vector<Node*> AStar::ConstructPath(Node* goalNode)
{
    // 경로 반환.

    // 출력용 경로 배열 선언.
    std::vector<Node*> path;
    Node* currentNode = goalNode;
    while (currentNode != nullptr)
    {
        path.emplace_back(currentNode);
        currentNode = currentNode->parent;
    }

    // 지금까지의 경로는 목표 -> 시작 노드 방향.
    // 따라서 이 순서를 뒤집어야 함.
    std::reverse(path.begin(), path.end());
    return path;
}

bool AStar::IsDestination(const Node* node)
{
    // 노드가 목표 노드와 위치가 같은지 비교.
    return *node == *goalNode;
}

bool AStar::IsInRange(int x, int y, const std::vector<std::vector<int>>& grid)
{
    // x, y 범위가 벗어나면 false.
    if (x < 0 || y < 0 || x >= (int)grid[0].size() || y >= (int)grid.size())
    {
        return false;
    }

    // 벗어나지 않았으면 true.
    return true;
}

bool AStar::HasVisited(int x, int y, float gCost)
{
    // 열린 리스트나 닫힌 리스트에 이미 해당 노드가 있으면 방문한 것으로 판단.
    for (int ix = 0; ix < (int)openList.size(); ++ix)
    {
        Node* node = openList[ix];
        if (node->position.getX() == x && node->position.getY() == y)
        {
            // 위치가 같고, 비용도 더 크면 방문할 이유 없음.
            if (node->getgCost() < gCost)
            {
                return true;
            }
            else if (node->getgCost() > gCost)
            {
                openList.erase(openList.begin() + ix);
                SafeDelete(node);
            }
        }
    }

    for (int ix = 0; ix < (int)closedList.size(); ++ix)
    {
        Node* node = closedList[ix];
        if (node->position.getX() == x && node->position.getY() == y)
        {
            // 위치가 같고, 비용도 높으면 방문할 이유 없음.
            if (node->getgCost() < gCost)
            {
                return true;
            }
            // 위치는 같으나 비용이 작다면, 기존 노드 제거.
            else if (node->getgCost() > gCost)
            {
                closedList.erase(closedList.begin() + ix);
                SafeDelete(node);
            }
        }
    }

    // 목록에 없다고 확인되면 방문하지 않은 것으로 판단.
    return false;
}

float AStar::CalculateHeuristic(Node* currentNode, Node* goalNode)
{
    //단순거리계산
    Position diff = *currentNode - *goalNode;

    //대각선길이로 구현
    return (float)std::sqrt(diff.getX() * diff.getX() + diff.getY() * diff.getY());
}
