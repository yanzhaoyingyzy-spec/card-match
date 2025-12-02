#ifndef GAMEMODEL_H
#define GAMEMODEL_H

#include "CardModel.h"
#include <vector>

class GameModel {
public:
    std::vector<CardModel> playfield;
    std::vector<CardModel> spareStack;
    CardModel trayCard;
};




#endif // GAMEMODEL_H

