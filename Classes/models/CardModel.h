#ifndef CARDMODEL_H
#define CARDMODEL_H

#include "cocos2d.h"

enum CardSuitType {
    CST_NONE = -1,
    CST_CLUBS,
    CST_DIAMONDS,
    CST_HEARTS,
    CST_SPADES,
    CST_NUM_CARD_SUIT_TYPES
};

enum CardFaceType {
    CFT_NONE = -1,
    CFT_ACE = 1,
    CFT_TWO,
    CFT_THREE,
    CFT_FOUR,
    CFT_FIVE,
    CFT_SIX,
    CFT_SEVEN,
    CFT_EIGHT,
    CFT_NINE,
    CFT_TEN,
    CFT_JACK,
    CFT_QUEEN,
    CFT_KING,
    CFT_NUM_CARD_FACE_TYPES
};




class CardModel {
public:
    CardModel() : face(CFT_NONE), suit(CST_NONE), isFaceUp(false), id(-1) {}
    CardModel(int f, int s, bool up = false, int _id = -1) : face(f), suit(s), isFaceUp(up), id(_id) {}
    int face;
    int suit;
    bool isFaceUp;
    int id;
};

#endif // CARDMODEL_H
