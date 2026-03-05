#pragma once
#include "QueueThing.h"
#include "Stack.h"
#include <string>

// 취소 재실행 시스템
class UndoSystem 
{
public:
    void ProcessInput(const std::string& input);
    void RunSystem();

private:
    void FlushQueue();
    void DoUndo();
    void DoRedo();
    void ShowStacks() const;

    QueueThing event_queue;
    Stack undo_stack;
    Stack redo_stack;
};
