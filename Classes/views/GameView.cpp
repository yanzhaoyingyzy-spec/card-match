/*#include "GameView.h"
#include "cocos2d.h"

using namespace cocos2d;

Scene* GameView::createScene() {
    auto scene = Scene::create();
    auto layer = GameView::create();
    layer->setTag(100); // 给 layer 一个固定 tag，方便其他地方查找
    scene->addChild(layer);
    return scene;
}

bool GameView::init() {
    if (!Layer::init()) return false;
    auto win = Director::getInstance()->getWinSize();
    // 背景层（绿地）
    auto bg = LayerColor::create(Color4B(20, 120, 20, 255), win.width, win.height);
    this->addChild(bg, -1);
    return true;
}


void GameView::addCardView(int id, CardView* v) {
    if (!v) return;
    _cardViews[id] = v;
    this->addChild(v);
}

CardView* GameView::getCardView(int id) const {
    auto it = _cardViews.find(id);
    if (it == _cardViews.end()) return nullptr;
    return it->second;
}

void GameView::playMatchAnimation(int cardId, const Vec2& dest, const std::function<void()>& finished) {
    auto v = getCardView(cardId);
    if (!v) { if (finished) finished(); return; }
    v->moveToAndReplace(dest, finished);
}
*/
/*#include "GameView.h"
#include "cocos2d.h"

using namespace cocos2d;

Scene* GameView::createScene() {
    auto scene = Scene::create();
    auto layer = GameView::create();
    layer->setTag(100);
    scene->addChild(layer);
    return scene;
}

bool GameView::init() {
    if (!Layer::init()) return false;
    auto win = Director::getInstance()->getWinSize();
    // 背景层（绿地）
    auto bg = LayerColor::create(Color4B(20, 120, 20, 255), win.width, win.height);
    bg->setPosition(Vec2::ZERO);
    this->addChild(bg, -1);
    return true;
}

void GameView::addCardView(int id, CardView* v) {
    if (!v) return;
    _cardViews[id] = v;
    this->addChild(v);
}

CardView* GameView::getCardView(int id) const {
    auto it = _cardViews.find(id);
    if (it == _cardViews.end()) return nullptr;
    return it->second;
}

void GameView::removeCardView(int id) {
    auto it = _cardViews.find(id);
    if (it == _cardViews.end()) return;
    CardView* v = it->second;
    if (v) {
        if (v->getParent()) v->removeFromParentAndCleanup(true);
    }
    _cardViews.erase(it);
}

void GameView::playMatchAnimation(int cardId, const Vec2& dest, const std::function<void()>& finished) {
    auto v = getCardView(cardId);
    if (!v) { if (finished) finished(); return; }
    // 提升 z-order 使其在最上层以便动画可见
    v->setLocalZOrder(1000);
    v->moveToAndReplace(dest, [v, finished]() {
        // 动画完成后把 z 恢复（可选）
        v->setLocalZOrder(0);
        if (finished) finished();
        });
}
*/
#include "GameView.h"
USING_NS_CC;

Scene* GameView::createScene() {
    auto scene = Scene::create();
    auto layer = GameView::create();
    scene->addChild(layer);
    return scene;
}

bool GameView::init() {
    if (!Layer::init()) return false;
    auto win = Director::getInstance()->getWinSize();

    auto bg = LayerColor::create(Color4B(20, 120, 20, 255), win.width, win.height);
    this->addChild(bg, -1);

    // 主牌区
    mainArea = LayerColor::create(Color4B(50, 200, 50, 255), 1080, 1500);
    mainArea->setAnchorPoint(Vec2(0, 0));
    mainArea->setPosition(0, win.height - 1500);
    this->addChild(mainArea, 1);

    // 堆牌区（手牌区顶部）
    trayArea = LayerColor::create(Color4B(80, 180, 80, 255), 1080, 580);
    trayArea->setAnchorPoint(Vec2(0, 0));
    trayArea->setPosition(0, 0);
    this->addChild(trayArea, 2);

    return true;
}

void GameView::addCardView(int id, CardView* v) {
    if (!v) return;
    _cardViews[id] = v;
    this->addChild(v, 3);
}

CardView* GameView::getCardView(int id) const {
    auto it = _cardViews.find(id);
    if (it == _cardViews.end()) return nullptr;
    return it->second;
}



void GameView::playMatchAnimation(int cardId, const Vec2& dest,
    const std::function<void()>& finished) {
    auto v = getCardView(cardId);
    if (!v) { if (finished) finished(); return; }
    v->moveToAndReplace(dest, finished);
}

Rect GameView::getStackRect() const {
    return trayArea->getBoundingBox();
}

Vec2 GameView::getPlayfieldPositionForIndex(int index) const {
    int cols = 3;
    int row = index / cols;
    int col = index % cols;

    float x = _cardSize.width / 2 + col * (_cardSize.width + 20);
    float y = mainArea->getContentSize().height - (_cardSize.height / 2 + row * (_cardSize.height + 20));

    return mainArea->getPosition() + Vec2(x, y);
}

Vec2 GameView::getStackPositionForIndex(int index) const {
    float x = _cardSize.width / 2 + index * 30;
    float y = _cardSize.height / 2;
    return trayArea->getPosition() + Vec2(x, y);
}

Vec2 GameView::getTrayTopPosition() const {
    return trayArea->getPosition() + Vec2(trayArea->getContentSize().width / 2,
        trayArea->getContentSize().height / 2);
}
