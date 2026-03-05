#include "RankSystem.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

// 지정된 csv 파일을 읽고 트리 구성
void RankSystem::LoadCsv(const std::string& filename) 
{
    std::ifstream file(filename);
    if (!file.is_open()) 
    {
        std::cerr << "[RankSystem::LoadCsv] 에러: 파일 열기 실패 " << filename << "\n";
        return;
    }

    std::string line;
    bool is_first = true;
    while (std::getline(file, line)) 
    {
        if (is_first) 
        {
            is_first = false;
            continue;
        }
        
        std::stringstream ss(line);
        std::string name_str, score_str;
        
        if (std::getline(ss, name_str, ',') && std::getline(ss, score_str, ',')) 
        {
            try 
            {
                int score = std::stoi(score_str);
                tree.PutPlayer(name_str, score);
            } 
            catch (...) 
            {
                std::cerr << "[RankSystem::LoadCsv] 에러: 잘못된 줄 스킵 " << line << "\n";
            }
        }
    }
    
    std::cout << "csv 파싱 완료\n";
    file.close();
}

// 텍스트 기반 명령어 파싱 및 실행
void RankSystem::ProcessCommand(const std::string& command_line) 
{
    std::stringstream ss(command_line);
    std::string command;
    ss >> command;

    if (command == "insert") 
    {
        std::string name;
        int score;
        if (ss >> name >> score) 
        {
            tree.PutPlayer(name, score);
            std::cout << "추가 완료\n";
        } 
        else 
        {
            std::cout << "에러: insert [이름] [점수] 사용 요망\n";
        }
    } 
    else if (command == "delete") 
    {
        std::string name;
        if (ss >> name) 
        {
            if (tree.RemovePlayer(name)) 
            {
                std::cout << "삭제 완료\n";
            } 
            else 
            {
                std::cout << "플레이어 탐색 실패\n";
            }
        } 
        else 
        {
            std::cout << "에러: delete [이름] 사용 요망\n";
        }
    } 
    else if (command == "find") 
    {
        std::string name;
        if (ss >> name) 
        {
            PlayerInfo* player = tree.GetPlayer(name);
            if (player != nullptr) 
            {
                std::cout << "검색 결과: " << player->name << " (" << player->score << "점)\n";
            } 
            else 
            {
                std::cout << "플레이어 탐색 실패\n";
            }
        } 
        else 
        {
            std::cout << "에러: find [이름] 사용 요망\n";
        }
    } 
    else if (command == "top") 
    {
        int count;
        if (ss >> count) 
        {
            tree.PrintTop(count);
        } 
        else 
        {
            std::cout << "에러: top [숫자] 사용 요망\n";
        }
    } 
    else if (command != "exit") 
    {
        std::cout << "잘못된 명령어 (허용: insert, delete, find, top, exit)\n";
    }
}

// 명령 프롬프트 루프 유지
void RankSystem::RunSystem() 
{
    std::cout << "=== 랭킹 시스템 ===\n";
    std::string input;
    while (true) 
    {
        std::cout << "> ";
        std::getline(std::cin, input);
        if (input.empty()) 
        {
            continue;
        }
        
        if (input == "exit") 
        {
            break;
        }
        ProcessCommand(input);
    }
}
