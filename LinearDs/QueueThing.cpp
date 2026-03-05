#include "QueueThing.h"
#include <iostream>

// 큐 생성
QueueThing::QueueThing() : head_node(nullptr), tail_node(nullptr) 
{
}

// 큐 소멸
QueueThing::~QueueThing() 
{
    while (!IsEmpty()) 
    {
        GetAction();
    }
}

// 큐에 데이터 추가
void QueueThing::PutAction(char action) 
{
    if (action == '\0') 
    {
        std::cerr << "[QueueThing::PutAction] 에러: 빈 액션\n";
        return;
    }

    Node* new_node = new Node(action);
    if (IsEmpty()) 
    {
        head_node = new_node;
        tail_node = new_node;
    } 
    else 
    {
        tail_node->next = new_node;
        tail_node = new_node;
    }
}

// 큐에서 데이터 꺼냄
char QueueThing::GetAction() 
{
    if (IsEmpty()) 
    {
        std::cerr << "[QueueThing::GetAction] 에러: 큐 비어있음\n";
        return '\0';
    }

    Node* target = head_node;
    char value = target->value;
    
    head_node = head_node->next;
    if (head_node == nullptr) 
    {
        tail_node = nullptr;
    }
    
    delete target;
    return value;
}

// 큐 빈 상태 점검
bool QueueThing::IsEmpty() const 
{
    return head_node == nullptr;
}
