#pragma once
#include "PlayerInfo.h"
#include <string>
#include <vector>

// 내 트리
class Tree 
{
public:
    Tree();
    ~Tree();

    void PutPlayer(const std::string& name, int score);
    bool RemovePlayer(const std::string& name);
    PlayerInfo* GetPlayer(const std::string& name);
    void PrintTop(int count) const;

private:
    struct Node 
    {
        PlayerInfo data;
        Node* left;
        Node* right;
        Node(const std::string& player_name, int player_score) : data{player_name, player_score}, left(nullptr), right(nullptr) 
        {
        }
    };

    Node* root_node;

    Node* PutRecursive(Node* node, const std::string& name, int score);
    Node* RemoveRecursive(Node* node, const std::string& name, bool& is_removed);
    Node* GetMinimum(Node* node);
    PlayerInfo* GetRecursive(Node* node, const std::string& name);
    void DestroyTree(Node* node);

    void GetAllPlayers(Node* node, std::vector<PlayerInfo>& array) const;
};
