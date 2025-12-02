/*#ifndef CARDVIEW_H
#define CARDVIEW_H

#include "cocos2d.h"
#include "../models/CardModel.h"
#include <functional>
*/

/**
 * CardView - visual representation. View only.
 * Emits a callback when clicked; callback receives the card's id.
 */



/*
class CardView : public cocos2d::Node {
public:
    using ClickCallback = std::function<void(int)>;
    // keep same signature (front/back) to avoid changing callers
    static CardView* createWithModel(const CardModel& m, const std::string& frontFile, const std::string& backFile);

    void setModel(const CardModel& m) { _model = m; }
    const CardModel& getModel() const { return _model; }

    void setClickCallback(ClickCallback cb) { _onClick = cb; }

    // play a simple move-to animation to destination and call finished callback
    void moveToAndReplace(const cocos2d::Vec2& dest, const std::function<void()>& finished = nullptr);

protected:
    bool initWithModel(const CardModel& m, const std::string& frontFile, const std::string& backFile);
    CardModel _model;
    std::string _frontFile, _backFile;
    ClickCallback _onClick;

    cocos2d::Sprite* _spriteDisplay = nullptr; // child sprite that shows the image
};

#endif // CARDVIEW_H


*/

/*#ifndef CARDVIEW_H
#define CARDVIEW_H

#include "cocos2d.h"
#include "../models/CardModel.h"
#include <functional>*/

/**
 * CardView - visual representation. View only.
 * Emits a callback when clicked; callback receives the card's id.
 */

/*class CardView : public cocos2d::Node {
public:
    using ClickCallback = std::function<void(int)>;

    // 只保留 frontFile 参数（移除了 backFile）
    static CardView* createWithModel(const CardModel& m, const std::string& frontFile);

    void setModel(const CardModel& m) { _model = m; }
    const CardModel& getModel() const { return _model; }

    void setClickCallback(ClickCallback cb) { _onClick = cb; }

    // play a simple move-to animation to destination and call finished callback
    void moveToAndReplace(const cocos2d::Vec2& dest, const std::function<void()>& finished = nullptr);

protected:
    // initWithModel 去掉 backFile 参数
    bool initWithModel(const CardModel& m, const std::string& frontFile);

    CardModel _model;
    std::string _frontFile;
    ClickCallback _onClick;

    cocos2d::Sprite* _spriteDisplay = nullptr; // child sprite that shows the image
};


#endif // CARDVIEW_H
*/


#ifndef CARDVIEW_H
#define CARDVIEW_H

#include "cocos2d.h"
#include "../models/CardModel.h"
#include <functional>

/**
 * CardView - 牌的视觉展示类（View层）
 * 提供点击回调和简单移动动画
 * 不再使用卡背面
 */

class CardView : public cocos2d::Node {
public:
    using ClickCallback = std::function<void(int)>;

    // 创建 CardView，只需要卡面图片
    static CardView* createWithModel(const CardModel& m, const std::string& frontFile);

    void setModel(const CardModel& m) { _model = m; }
    const CardModel& getModel() const { return _model; }

    void setClickCallback(ClickCallback cb) { _onClick = cb; }

    // 简单移动动画到目标位置
    void moveToAndReplace(const cocos2d::Vec2& dest, const std::function<void()>& finished = nullptr);


protected:
    // 初始化函数
    bool initWithModel(const CardModel& m, const std::string& frontFile);

    CardModel _model;                    // 卡牌数据模型
    std::string _frontFile;              // 卡面图片路径
    ClickCallback _onClick;              // 点击回调

    cocos2d::Node* _displayNode = nullptr; // 实际显示的节点，Sprite 或 LayerColor+Label
};

#endif // CARDVIEW_H


