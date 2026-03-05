#pragma once

// 스택
class Stack 
{
public:
    Stack();
    ~Stack();

    void PushAction(char action);
    char PopAction();
    bool IsEmpty() const;
    void ClearStack();
    void PrintStack() const;

private:
    struct Node 
    {
        char value;
        Node* next;
        Node(char v) : value(v), next(nullptr) 
        {
        }
    };
    
    Node* top_node;
};
