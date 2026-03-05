#include "UndoSystem.h"
#include <iostream>

// 입력 명령어 분기 처리
void UndoSystem::ProcessInput(const std::string& input) 
{
    if (input.empty()) 
    {
        std::cerr << "[UndoSystem::ProcessInput] 에러: 빈 입력\n";
        return;
    }

    if (input == "undo") 
    {
        DoUndo();
    } 
    else if (input == "redo") 
    {
        DoRedo();
    } 
    else if (input == "show") 
    {
        ShowStacks();
    } 
    else if (input.length() == 1 && input[0] >= 'A' && input[0] <= 'E') 
    {
        event_queue.PutAction(input[0]);
        FlushQueue();
    } 
    else 
    {
        std::cout << "잘못된 명령어 (허용: A, B, C, D, E, undo, redo, show)\n";
    }
}

// 큐의 모든 입력을 스택으로 이동
void UndoSystem::FlushQueue() 
{
    bool is_new_action = false;
    while (!event_queue.IsEmpty()) 
    {
        char action = event_queue.GetAction();
        undo_stack.PushAction(action);
        is_new_action = true;
    }

    if (is_new_action) 
    {
        redo_stack.ClearStack();
    }
}

// 이전 작업 취소
void UndoSystem::DoUndo() 
{
    if (undo_stack.IsEmpty()) 
    {
        std::cerr << "[UndoSystem::DoUndo] 에러: 취소할 내역 없음\n";
        return;
    }

    char action = undo_stack.PopAction();
    redo_stack.PushAction(action);
    std::cout << "undo 실행: " << action << "\n";
}

// 취소한 작업 재실행
void UndoSystem::DoRedo() 
{
    if (redo_stack.IsEmpty()) 
    {
        std::cerr << "[UndoSystem::DoRedo] 에러: 재실행 내역 없음\n";
        return;
    }

    char action = redo_stack.PopAction();
    undo_stack.PushAction(action);
    std::cout << "redo 실행: " << action << "\n";
}

// 현재 스택 상태 확인
void UndoSystem::ShowStacks() const 
{
    std::cout << "--- undo 스택 ---\n";
    undo_stack.PrintStack();
    std::cout << "\n\n--- redo 스택 ---\n";
    redo_stack.PrintStack();
    std::cout << "\n";
}

// 메인 루프 실행
void UndoSystem::RunSystem() 
{
    std::cout << "시스템 시작\n";

    std::string input;
    while (true) 
    {
        std::cout << "> ";
        std::cin >> input;

        if (input == "exit") 
        {
            break;
        }

        ProcessInput(input);
    }
}
