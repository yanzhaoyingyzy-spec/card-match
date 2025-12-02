#include "GameController.h"
#include "cocos2d.h"

USING_NS_CC;


GameController::GameController(GameView* view)
    : _view(view), _trayTopCard(nullptr) {
}



GameController::~GameController() {}

void GameController::startGame(const std::string& levelFile) {
    // 这里假设 levelFile 可以解析，这里简化直接创建一些卡牌
    setupCards();
    setupTouchHandling();
}

void GameController::setupCards() {
    // 清理之前的卡牌
    _playfieldCards.clear();
    _moveHistory.clear();

    // 创建 6 张主牌区卡牌
    for (int i = 0; i < 6; ++i) {
        CardView* card = CardView::create("res/card_general.png", i + 1);
        Vec2 pos = _view->getPlayfieldPositionForIndex(i);
        card->setPosition(pos);
        _view->addCardView(i + 1, card);
        _playfieldCards.push_back(card);
    }

    // 创建手牌区顶部卡牌
    _trayTopCard = CardView::create("res/card_general.png", 100);
    _trayTopCard->setPosition(_view->getTrayTopPosition());
    _view->addCardView(100, _trayTopCard);
}

void GameController::setupTouchHandling() {
    auto listener = EventListenerTouchOneByOne::create();
    listener->onTouchBegan = [this](Touch* touch, Event* event) {
        Vec2 location = touch->getLocation();
        for (auto card : _playfieldCards) {
            if (card->getBoundingBox().containsPoint(location)) {
                handleCardClicked(card);
                return true;
            }
        }
        return false;
        };
    _view->_eventDispatcher->addEventListenerWithSceneGraphPriority(listener, _view);
}

void GameController::handleCardClicked(CardView* clickedCard) {
    if (!clickedCard || !canMatch(clickedCard, _trayTopCard)) return;

    // 保存到撤销栈
    _moveHistory.push_back(std::make_pair(clickedCard, _trayTopCard));

    // 执行动画移动
    moveCardToTrayTop(clickedCard);

    // 更新手牌区顶部卡牌
    _trayTopCard = clickedCard;

    // 从主牌区移除
    _playfieldCards.erase(std::remove(_playfieldCards.begin(), _playfieldCards.end(), clickedCard), _playfieldCards.end());
}

bool GameController::canMatch(CardView* playfieldCard, CardView* trayCard) {
    if (!playfieldCard || !trayCard) return false;
    // 简单规则：点数差 1
    int diff = abs(playfieldCard->getValue() - trayCard->getValue());
    return diff == 1;
}

void GameController::moveCardToTrayTop(CardView* playfieldCard) {
    if (!playfieldCard) return;
    Vec2 dest = _view->getTrayTopPosition();
    _view->playMatchAnimation(playfieldCard->getValue(), dest, nullptr);
}

void GameController::undo() {
    if (_moveHistory.empty()) return;

    auto last = _moveHistory.back();
    _moveHistory.pop_back();

    CardView* movedCard = last.first;
    CardView* previousTrayCard = last.second;

    // 将 movedCard 放回主牌区
    Vec2 pos = _view->getPlayfieldPositionForIndex(_playfieldCards.size());
    movedCard->setPosition(pos);
    _playfieldCards.push_back(movedCard);

    // 更新手牌区顶部
    _trayTopCard = previousTrayCard;
}
