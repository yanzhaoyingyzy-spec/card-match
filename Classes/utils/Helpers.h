#ifndef HELPERS_H
#define HELPERS_H

#include "cocos2d.h"
#include <string>

inline std::string cardResourcePath(int suit, int face) {
    char buf[128];
    snprintf(buf, sizeof(buf), "res/cards/suit_%d_face_%d.png", suit, face);
    return std::string(buf);
}




#endif // HELPERS_H
