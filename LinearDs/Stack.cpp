#include "Stack.h"
#include <iostream>

// 스택 생성
Stack::Stack() : top_node(nullptr) 
{
}

// 스택 소멸
Stack::~Stack() 
{
    ClearStack();
}

// 스택에 요소 추가
void Stack::PushAction(char action) 
{
    if (action == '\0') 
    {
        std::cerr << "[Stack::PushAction] 에러: 빈 액션\n";
        return;
    }

    Node* new_node = new Node(action);
    new_node->next = top_node;
    top_node = new_node;
}

// 스택에서 요소 제거 후 반환
char Stack::PopAction() 
{
    if (IsEmpty()) 
    {
        return '\0';
    }

    Node* target = top_node;
    char value = target->value;
    top_node = top_node->next;
    
    delete target;
    return value;
}

// 스택 비어있는지 확인
bool Stack::IsEmpty() const 
{
    return top_node == nullptr;
}

// 스택 초기화
void Stack::ClearStack() 
{
    while (!IsEmpty()) 
    {
        PopAction();
    }
}

// 스택 내용 출력
void Stack::PrintStack() const 
{
    if (IsEmpty()) 
    {
        std::cout << "(비어있음)";
        return;
    }
    
    Node* current = top_node;
    while (current != nullptr) 
    {
        std::cout << current->value << " ";
        current = current->next;
    }
}
