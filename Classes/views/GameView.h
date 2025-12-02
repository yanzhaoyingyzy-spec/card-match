/*#ifndef GAMEVIEW_H
#define GAMEVIEW_H

#include "cocos2d.h"
#include "../models/GameModel.h"
#include "CardView.h"
#include <map>
#include <functional>

class GameView : public cocos2d::Layer {
public:
    static cocos2d::Scene* createScene();

    virtual bool init() override;
    CREATE_FUNC(GameView);

    void addCardView(int id, CardView* v);
    CardView* getCardView(int id) const;
    void playMatchAnimation(int cardId, const cocos2d::Vec2& dest, const std::function<void()>& finished = nullptr);

protected:
    std::map<int, CardView*> _cardViews;
};

#endif // GAMEVIEW_H
*/

/*#ifndef GAMEVIEW_H
#define GAMEVIEW_H

#include "cocos2d.h"
#include "../models/GameModel.h"
#include "CardView.h"
#include <map>
#include <functional>

class GameView : public cocos2d::Layer {
public:
    static cocos2d::Scene* createScene();

    virtual bool init() override;

    CREATE_FUNC(GameView);

    void addCardView(int id, CardView* v);
    CardView* getCardView(int id) const;
    void removeCardView(int id);

    void playMatchAnimation(int cardId, const cocos2d::Vec2& dest, const std::function<void()>& finished = nullptr);

protected:
    std::map<int, CardView*> _cardViews;
};

#endif // GAMEVIEW_H
*/

#ifndef GAMEVIEW_H
#define GAMEVIEW_H

#include "cocos2d.h"
#include "CardView.h"
#include <map>
#include <functional>

class GameView : public cocos2d::Layer {
public:
    static cocos2d::Scene* createScene();
    virtual bool init() override;
    CREATE_FUNC(GameView);



    void addCardView(int id, CardView* v);
    CardView* getCardView(int id) const;
    void playMatchAnimation(int cardId, const cocos2d::Vec2& dest,
        const std::function<void()>& finished = nullptr);

    cocos2d::LayerColor* mainArea;  // 主牌区
    cocos2d::LayerColor* trayArea;  // 手牌区顶部

    cocos2d::Size _cardSize = cocos2d::Size(150, 200);

    cocos2d::Rect getStackRect() const;
    cocos2d::Vec2 getPlayfieldPositionForIndex(int index) const;
    cocos2d::Vec2 getStackPositionForIndex(int index) const;
    cocos2d::Vec2 getTrayTopPosition() const;

protected:
    std::map<int, CardView*> _cardViews;
};

#endif
