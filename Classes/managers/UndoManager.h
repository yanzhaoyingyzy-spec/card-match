#ifndef UNDOMANAGER_H
#define UNDOMANAGER_H

#include "../models/CardModel.h"
#include "cocos2d.h"
#include <vector>

struct UndoRecord {
    int cardId;
    cocos2d::Vec2 fromPos;
    cocos2d::Vec2 toPos;
    CardModel prevTrayCard;
};




class UndoManager {
public:
    void push(const UndoRecord& r) { _stack.push_back(r); }
    bool canUndo() const { return !_stack.empty(); }
    UndoRecord pop() { UndoRecord r = _stack.back(); _stack.pop_back(); return r; }
    void clear() { _stack.clear(); }
private:
    std::vector<UndoRecord> _stack;
};

#endif // UNDOMANAGER_H
