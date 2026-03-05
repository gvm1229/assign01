#pragma once
#include "Tree.h"
#include <string>

// 랭킹 시스템
class RankSystem 
{
public:
    void LoadCsv(const std::string& filename);
    void RunSystem();

private:
    void ProcessCommand(const std::string& command_line);

    Tree tree;
};
