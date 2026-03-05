#include "Tree.h"
#include <iostream>
#include <vector>
#include <algorithm>

// 트리 생성
Tree::Tree() : root_node(nullptr) 
{
}

// 트리 소멸
Tree::~Tree() 
{
    DestroyTree(root_node);
}

// 트리 노드 재귀적 소멸
void Tree::DestroyTree(Node* node) 
{
    if (node) 
    {
        DestroyTree(node->left);
        DestroyTree(node->right);
        delete node;
    }
}

// 새 플레이어 노드 추가
void Tree::PutPlayer(const std::string& name, int score) 
{
    if (name.empty()) 
    {
        std::cerr << "[Tree::PutPlayer] 에러: 빈 이름\n";
        return;
    }

    root_node = PutRecursive(root_node, name, score);
}

// 재귀적으로 삽입 위치 탐색
Tree::Node* Tree::PutRecursive(Node* node, const std::string& name, int score) 
{
    if (node == nullptr) 
    {
        return new Node(name, score);
    }
    
    if (name < node->data.name) 
    {
        node->left = PutRecursive(node->left, name, score);
    } 
    else if (name > node->data.name) 
    {
        node->right = PutRecursive(node->right, name, score);
    } 
    else 
    {
        node->data.score = score;
    }

    return node;
}

// 플레이어 정보 반환
PlayerInfo* Tree::GetPlayer(const std::string& name) 
{
    if (name.empty()) 
    {
        return nullptr;
    }

    return GetRecursive(root_node, name);
}

// 재귀적으로 플레이어 탐색
PlayerInfo* Tree::GetRecursive(Node* node, const std::string& name) 
{
    if (node == nullptr) 
    {
        return nullptr;
    }
    
    if (name == node->data.name) 
    {
        return &node->data;
    } 
    else if (name < node->data.name) 
    {
        return GetRecursive(node->left, name);
    } 
    else 
    {
        return GetRecursive(node->right, name);
    }
}

// 특정 이름의 노드 제거
bool Tree::RemovePlayer(const std::string& name) 
{
    if (name.empty()) 
    {
        return false;
    }
    
    bool is_removed = false;
    root_node = RemoveRecursive(root_node, name, is_removed);
    
    return is_removed;
}

// 최소값을 가진 노드 탐색
Tree::Node* Tree::GetMinimum(Node* node) 
{
    while (node && node->left != nullptr) 
    {
        node = node->left;
    }
    
    return node;
}

// 재귀적으로 위치를 찾아 노드 해제
Tree::Node* Tree::RemoveRecursive(Node* node, const std::string& name, bool& is_removed) 
{
    if (node == nullptr) 
    {
        return nullptr;
    }
    
    if (name < node->data.name) 
    {
        node->left = RemoveRecursive(node->left, name, is_removed);
    } 
    else if (name > node->data.name) 
    {
        node->right = RemoveRecursive(node->right, name, is_removed);
    } 
    else 
    {
        is_removed = true;
        if (node->left == nullptr) 
        {
            Node* temp = node->right;
            delete node;
            return temp;
        } 
        else if (node->right == nullptr) 
        {
            Node* temp = node->left;
            delete node;
            return temp;
        }
        
        Node* temp = GetMinimum(node->right);
        node->data = temp->data;
        node->right = RemoveRecursive(node->right, temp->data.name, is_removed);
    }
    
    return node;
}

// 트리의 모든 요소를 배열에 삽입
void Tree::GetAllPlayers(Node* node, std::vector<PlayerInfo>& array) const 
{
    if (node != nullptr) 
    {
        GetAllPlayers(node->left, array);
        array.push_back(node->data);
        GetAllPlayers(node->right, array);
    }
}

// 누적된 배열을 기준에 따라 정렬하고 출력
void Tree::PrintTop(int count) const 
{
    if (count <= 0) 
    {
        std::cerr << "[Tree::PrintTop] 에러: k값 1 이상 필요\n";
        return;
    }
    
    std::vector<PlayerInfo> array;
    GetAllPlayers(root_node, array);
    
    std::sort(array.begin(), array.end(), [](const PlayerInfo& a, const PlayerInfo& b) 
    {
        if (a.score == b.score) 
        {
            return a.name < b.name;
        }
        return a.score > b.score;
    });
    
    std::cout << "--- 상위 " << count << "명 ---\n";
    int limit = std::min(count, static_cast<int>(array.size()));
    for (int i = 0; i < limit; ++i) 
    {
        std::cout << i + 1 << "위: " << array[i].name << " (" << array[i].score << "점)\n";
    }
    
    if (limit == 0) 
    {
        std::cout << "등록된 플레이어 없음\n";
    }
}
