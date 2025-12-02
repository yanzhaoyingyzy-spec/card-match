#ifndef UNDOMODEL_H
#define UNDOMODEL_H

#include "CardModel.h"
#include "cocos2d.h"

struct UndoRecord {
    int cardId;
    cocos2d::Vec2 fromPos;
    cocos2d::Vec2 toPos;
    CardModel prevTrayCard; // full previous tray model so we can restore
};




#endif // UNDOMODEL_H
