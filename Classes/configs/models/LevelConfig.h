#ifndef LEVELCONFIG_H
#define LEVELCONFIG_H

#include <vector>
#include "cocos2d.h"

struct CardConfig {
    int face;
    int suit;
    cocos2d::Vec2 pos;
};

class LevelConfig {
public:
    std::vector<CardConfig> playfield;
    std::vector<CardConfig> stack;
};




#endif // LEVELCONFIG_H
