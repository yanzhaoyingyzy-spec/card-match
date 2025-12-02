/*/#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include "../models/GameModel.h"
#include "../views/GameView.h"
#include "../managers/UndoManager.h"
#include <string>

class GameController {
public:
    GameController(GameView* view);
    ~GameController();
    void startGame(const std::string& levelPath);
    bool handleCardClick(int cardId);
    void undo();
private:
    GameModel _model;
    GameView* _view;
    UndoManager _undoManager;
    int findPlayfieldIndexById(int id);
};



#endif // GAMECONTROLLER_H
*/


#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include "cocos2d.h"
#include "../views/GameView.h"
#include "../views/CardView.h"
#include <vector>
#include <functional>

class GameController {
public:
    GameController(GameView* view);
    ~GameController();

    void startGame(const std::string& levelFile);

    // 撤销上一步移动
    void undo();

private:
    GameView* _view;

    // 主牌区和手牌区当前卡牌列表
    std::vector<CardView*> _playfieldCards;
    CardView* _trayTopCard;

    // 撤销栈
    std::vector<std::pair<CardView*, CardView*>> _moveHistory;

    // 初始化主牌区和手牌区卡牌
    void setupCards();

    // 绑定点击事件
    void setupTouchHandling();

    // 处理点击
    void handleCardClicked(CardView* clickedCard);

    // 判断是否可匹配
    bool canMatch(CardView* playfieldCard, CardView* trayCard);

    // 执行动画移动
    void moveCardToTrayTop(CardView* playfieldCard);
};

#endif
