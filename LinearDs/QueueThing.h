#pragma once

// 큐 역할
class QueueThing 
{
public:
    QueueThing();
    ~QueueThing();

    void PutAction(char action);
    char GetAction();
    bool IsEmpty() const;

private:
    struct Node 
    {
        char value;
        Node* next;
        Node(char v) : value(v), next(nullptr) 
        {
        }
    };
    
    Node* head_node;
    Node* tail_node;
};
