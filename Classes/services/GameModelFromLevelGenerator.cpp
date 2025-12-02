#include "services/GameModelFromLevelGenerator.h"

GameModel GameModelFromLevelGenerator::fromLevel(const LevelConfig& cfg) {
    GameModel gm;
    int id = 1;
    for (auto& c : cfg.playfield) {
        gm.playfield.emplace_back(c.face, c.suit, true, id++);
    }
    for (auto& c : cfg.stack) {
        gm.spareStack.emplace_back(c.face, c.suit, false, id++);
    }
    return gm;



}
