#ifndef LEVELCONFIGLOADER_H
#define LEVELCONFIGLOADER_H

#include "configs/models/LevelConfig.h"
#include <string>

class LevelConfigLoader {
public:
    // Returns empty LevelConfig if file not found / parse error
    static LevelConfig loadFromJson(const std::string& path);
};




#endif // LEVELCONFIGLOADER_H
