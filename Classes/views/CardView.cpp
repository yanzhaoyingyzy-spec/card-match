/*#include "views/CardView.h"
#include "cocos2d.h"

using namespace cocos2d;

CardView* CardView::createWithModel(const CardModel& m, const std::string& frontFile, const std::string& backFile) {
    CardView* v = new (std::nothrow) CardView();
    if (v && v->initWithModel(m, frontFile, backFile)) {
        v->autorelease();
        return v;
    }
    CC_SAFE_DELETE(v);
    return nullptr;
}

bool CardView::initWithModel(const CardModel& m, const std::string& frontFile, const std::string& backFile) {
    _model = m;
    _frontFile = frontFile;
    _backFile = backFile;

    // init Node (not Sprite) - we'll create a child sprite to display image
    if (!Node::init()) return false;

    // try to load front image using FileUtils (search path must include "res")
    auto fu = FileUtils::getInstance();
    std::string frontPath = fu->fullPathForFilename(_frontFile);
    if (frontPath.empty()) {
        // if not found, try direct path as provided
        frontPath = _frontFile;
    }

    // create child sprite if possible
    if (FileUtils::getInstance()->isFileExist(frontPath)) {
        _spriteDisplay = Sprite::create(frontPath);
    }
    else {
        // fallback: create a colored rectangle + label with face number
        _spriteDisplay = Sprite::create();
        // use DrawNode or LayerColor via a sprite texture workaround: just create a plain empty sprite and add label
        Size size(160, 240);
        _spriteDisplay->setTextureRect(Rect(0, 0, size.width, size.height));
        _spriteDisplay->setContentSize(size);
        auto layerColor = LayerColor::create(Color4B(255, 255, 255, 255), size.width, size.height);
        layerColor->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        layerColor->setPosition(Vec2(size.width / 2, size.height / 2));
        _spriteDisplay->addChild(layerColor, -1);
        auto label = Label::createWithSystemFont(std::to_string(_model.face), "Arial", 32);
        label->setPosition(size.width / 2, size.height / 2);
        _spriteDisplay->addChild(label);
    }

    // ensure anchor middle for easier movement
    _spriteDisplay->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
    // set node content size same as sprite
    this->setContentSize(_spriteDisplay->getContentSize());
    _spriteDisplay->setPosition(this->getContentSize() / 2);
    this->addChild(_spriteDisplay);

    // Add touch listener to node (so clicking anywhere on the card triggers it)
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [this](Touch* t, Event* e)->bool {
        Vec2 p = this->convertToNodeSpace(t->getLocation());
        Rect r = Rect(0, 0, this->getContentSize().width, this->getContentSize().height);
        if (r.containsPoint(p)) {
            if (_onClick) _onClick(_model.id);
            return true;
        }
        return false;
        };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
    return true;
}

void CardView::moveToAndReplace(const Vec2& dest, const std::function<void()>& finished) {
    // move the entire node
    auto move = MoveTo::create(0.2f, dest);
    auto seq = Sequence::create(move, CallFunc::create([finished]() { if (finished) finished(); }), nullptr);
    this->runAction(seq);
}


*/


/*#include "views/CardView.h"
#include "cocos2d.h"

using namespace cocos2d;

CardView* CardView::createWithModel(const CardModel& m, const std::string& frontFile) {
    CardView* v = new (std::nothrow) CardView();
    if (v && v->initWithModel(m, frontFile)) {
        v->autorelease();
        return v;
    }
    CC_SAFE_DELETE(v);
    return nullptr;
}

bool CardView::initWithModel(const CardModel& m, const std::string& frontFile) {
    _model = m;
    _frontFile = frontFile;

    // init Node (not Sprite) - we'll create a child sprite to display image
    if (!Node::init()) return false;

    // try to load front image using FileUtils (search path must include "res")
    auto fu = FileUtils::getInstance();
    std::string frontPath = fu->fullPathForFilename(_frontFile);
    if (frontPath.empty()) {
        // if not found, try direct path as provided
        frontPath = _frontFile;
    }

    // create child sprite if possible
    if (FileUtils::getInstance()->isFileExist(frontPath)) {
        _spriteDisplay = Sprite::create(frontPath);
    }
    else {
        // fallback: create a colored rectangle + label with face number
        _spriteDisplay = Sprite::create();
        Size size(160, 240);
        _spriteDisplay->setTextureRect(Rect(0, 0, size.width, size.height));
        _spriteDisplay->setContentSize(size);
        auto layerColor = LayerColor::create(Color4B(255, 255, 255, 255), size.width, size.height);
        layerColor->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        layerColor->setPosition(Vec2(size.width / 2, size.height / 2));
        _spriteDisplay->addChild(layerColor, -1);
        auto label = Label::createWithSystemFont(std::to_string(_model.face), "Arial", 32);
        label->setPosition(size.width / 2, size.height / 2);
        _spriteDisplay->addChild(label);
    }

    // ensure anchor middle for easier movement
    _spriteDisplay->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
    // set node content size same as sprite
    this->setContentSize(_spriteDisplay->getContentSize());
    _spriteDisplay->setPosition(this->getContentSize() / 2);
    this->addChild(_spriteDisplay);

    // Add touch listener to node (so clicking anywhere on the card triggers it)
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [this](Touch* t, Event* e)->bool {
        Vec2 p = this->convertToNodeSpace(t->getLocation());
        Rect r = Rect(0, 0, this->getContentSize().width, this->getContentSize().height);
        if (r.containsPoint(p)) {
            if (_onClick) _onClick(_model.id);
            return true;
        }
        return false;
        };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
    return true;
}

void CardView::moveToAndReplace(const Vec2& dest, const std::function<void()>& finished) {
    // move the entire node
    auto move = MoveTo::create(0.2f, dest);
    auto seq = Sequence::create(move, CallFunc::create([finished]() { if (finished) finished(); }), nullptr);
    this->runAction(seq);
}
*/

/*#include "views/CardView.h"
#include "cocos2d.h"

using namespace cocos2d;

CardView* CardView::createWithModel(const CardModel& m, const std::string& frontFile) {
    CardView* v = new (std::nothrow) CardView();
    if (v && v->initWithModel(m, frontFile)) {
        v->autorelease();
        return v;
    }
    CC_SAFE_DELETE(v);
    return nullptr;
}

bool CardView::initWithModel(const CardModel& m, const std::string& frontFile) {
    _model = m;
    _frontFile = frontFile;

    if (!Node::init()) return false;

    Size size(160, 240);

    // 尝试加载卡面图片
    std::string frontPath = FileUtils::getInstance()->fullPathForFilename(_frontFile);
    CCLOG("Card image path: %s", frontPath.c_str());

    if (!frontPath.empty() && FileUtils::getInstance()->isFileExist(frontPath)) {
        // 图片存在，使用 Sprite
        auto sprite = Sprite::create(frontPath);
        if (!sprite) {
            CCLOG("Warning: Failed to create Sprite from %s", frontPath.c_str());
        }
        sprite->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        sprite->setPosition(size / 2);
        this->addChild(sprite);
        _displayNode = sprite;
    }
    else {
        CCLOG("Warning: Card image not found, using fallback color & label");

        // 图片不存在，直接用 LayerColor + Label
        auto layer = LayerColor::create(Color4B(255, 255, 255, 255), size.width, size.height);
        layer->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        layer->setPosition(size / 2);
        this->addChild(layer);

        auto label = Label::createWithSystemFont(std::to_string(_model.face), "Arial", 32);
        label->setPosition(size / 2);
        this->addChild(label);

        _displayNode = layer; // fallback 显示节点
    }

    this->setContentSize(size);

    // 点击监听
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [this](Touch* t, Event* e) -> bool {
        Vec2 p = this->convertToNodeSpace(t->getLocation());
        Rect r(0, 0, this->getContentSize().width, this->getContentSize().height);
        if (r.containsPoint(p)) {
            if (_onClick) _onClick(_model.id);
            return true;
        }
        return false;
        };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    return true;
}

void CardView::moveToAndReplace(const Vec2& dest, const std::function<void()>& finished) {
    auto move = MoveTo::create(0.2f, dest);
    auto seq = Sequence::create(move, CallFunc::create([finished]() { if (finished) finished(); }), nullptr);
    this->runAction(seq);
}
*/

#include "views/CardView.h"
#include "cocos2d.h"

using namespace cocos2d;

CardView* CardView::createWithModel(const CardModel& m, const std::string& frontFile) {
    CardView* v = new (std::nothrow) CardView();
    if (v && v->initWithModel(m, frontFile)) {
        v->autorelease();
        return v;
    }
    CC_SAFE_DELETE(v);
    return nullptr;
}

/*bool CardView::initWithModel(const CardModel& m, const std::string& frontFile) {
    _model = m;
    _frontFile = frontFile;

    if (!Node::init()) return false;

    // 固定卡牌大小（你可以根据需要调整）
    Size size(160, 240);
    this->setContentSize(size);

    // 调试：在 CardView 上画一个红色边框（临时，用以确认 Node 是否渲染）
    // 运行确认后可以注释或删除下面两行
    auto debugRect = DrawNode::create();
    debugRect->drawRect(Vec2::ZERO, Vec2(size.width, size.height), Color4F::RED);
    this->addChild(debugRect, 1000);

    // 尝试加载卡面图片（路径基于 Resources 搜索）
    std::string frontPath = FileUtils::getInstance()->fullPathForFilename(_frontFile);
    CCLOG("Card image request: %s  -> resolved: %s", _frontFile.c_str(), frontPath.c_str());

    if (!frontPath.empty() && FileUtils::getInstance()->isFileExist(frontPath)) {
        // 图片存在则用 Sprite
        auto sprite = Sprite::create(frontPath);
        if (!sprite) {
            CCLOG("Warning: Sprite::create returned nullptr for %s", frontPath.c_str());
        }
        else {
            sprite->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
            sprite->setPosition(size / 2);
            // 如果图片尺寸不等于 size，可以缩放以适配（可选）
            // sprite->setScaleX(size.width / sprite->getContentSize().width);
            // sprite->setScaleY(size.height / sprite->getContentSize().height);
            this->addChild(sprite);
            _displayNode = sprite;
        }
    }

    if (!_displayNode) {
        // fallback：直接用 LayerColor + Label 显示，不用空 Sprite
        CCLOG("Using fallback LayerColor for card id=%d face=%d", _model.id, _model.face);
        auto layer = LayerColor::create(Color4B(255, 255, 255, 255), size.width, size.height);
        layer->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        layer->setPosition(size / 2);
        this->addChild(layer);

        auto label = Label::createWithSystemFont(std::to_string(_model.face), "Arial", 32);
        label->setPosition(size / 2);
        this->addChild(label);



        _displayNode = layer;
    }*/
    // 在 CardView.cpp 的 initWithModel 开头处替换为这个版本：
bool CardView::initWithModel(const CardModel& m, const std::string& frontFile) {
    _model = m;
    _frontFile = frontFile;

    if (!Node::init()) return false;

    Size size(160, 240);
    this->setContentSize(size);

    // 尝试加载卡面图片，并打印调试信息
    std::string frontPath = FileUtils::getInstance()->fullPathForFilename(_frontFile);
    CCLOG("CardView: requested frontFile='%s'", _frontFile.c_str());
    CCLOG("CardView: fullPathForFilename -> '%s'", frontPath.c_str());

    bool fileExists = false;
    if (!frontPath.empty()) fileExists = FileUtils::getInstance()->isFileExist(frontPath);
    CCLOG("CardView: fileExists = %s", fileExists ? "true" : "false");

    if (fileExists) {
        auto sprite = Sprite::create(frontPath);
        if (sprite) {
            CCLOG("CardView: created Sprite for card id=%d using '%s'", _model.id, frontPath.c_str());
            sprite->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
            sprite->setPosition(size / 2);
            this->addChild(sprite);
            _displayNode = sprite;
        }
        else {
            CCLOG("CardView: Sprite::create returned nullptr for path '%s'", frontPath.c_str());
        }
    }



    if (!fileExists) {
        CCLOG("CardView: using fallback LayerColor + Label for card id=%d", _model.id);
        auto layer = LayerColor::create(Color4B(255, 255, 255, 255), size.width, size.height);
        layer->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        layer->setPosition(size / 2);
        this->addChild(layer);

        auto label = Label::createWithSystemFont(std::to_string(_model.face), "Arial", 32);
        label->setPosition(size / 2);
        this->addChild(label);

        _displayNode = layer;
    }

   




    // 点击监听（卡牌任意位置）
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [this](Touch* t, Event* e) -> bool {
        Vec2 p = this->convertToNodeSpace(t->getLocation());
        Rect r(0, 0, this->getContentSize().width, this->getContentSize().height);
        if (r.containsPoint(p)) {
            if (_onClick) _onClick(_model.id);
            return true;
        }
        return false;
        };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    return true;
}

void CardView::moveToAndReplace(const Vec2& dest, const std::function<void()>& finished) {
    auto move = MoveTo::create(0.2f, dest);
    auto seq = Sequence::create(move, CallFunc::create([finished]() { if (finished) finished(); }), nullptr);
    this->runAction(seq);
}
