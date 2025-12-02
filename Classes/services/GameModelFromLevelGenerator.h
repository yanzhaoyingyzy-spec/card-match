#ifndef GAMEMODELFROMLEVELGENERATOR_H
#define GAMEMODELFROMLEVELGENERATOR_H

#include "../models/GameModel.h"
#include "../configs/models/LevelConfig.h"

class GameModelFromLevelGenerator {
public:
    static GameModel fromLevel(const LevelConfig& cfg);
};




#endif // GAMEMODELFROMLEVELGENERATOR_H
