/*#include "HelloWorldScene.h"
#include "views/GameView.h"
#include "controllers/GameController.h"
#include "cocos2d.h"

using namespace cocos2d;

Scene* HelloWorld::createScene()
{
    return GameView::createScene();
}

bool HelloWorld::init()
{
    if (!Layer::init()) return false;

    // 直接替换场景为 GameView 场景（createScene 已把 GameView 加入）
    auto scene = GameView::createScene();
    Director::getInstance()->replaceScene(scene);

    // 获取 GameView 层指针 —— 我们在 GameView::createScene() 中把 layer 作为 scene 的子节点
    // 取出第一个 child 并尝试 dynamic_cast
    GameView* gameView = nullptr;
    for (auto child : scene->getChildren()) {
        gameView = dynamic_cast<GameView*>(child);
        if (gameView) break;
    }

    if (!gameView) {
        CCLOG("GameView not found in scene children");
        return true;
    }

    // 创建 controller 并保存为 scene 的 user object（或 attach 到 layer）
    auto controller = new GameController(gameView);
    // 保证 controller 在场景销毁时释放（简单方案：将其地址保存在 layer tag 中或让 view 持有 pointer）
    // 这里做最简单：把 controller 的指针存在 layer 的 user data（注意生命周期）
    scene->setUserData(controller);

    std::string levelPath = FileUtils::getInstance()->fullPathForFilename("levels/level1.json");
    controller->startGame(levelPath);

    // 绑定 U 键撤销（方便测试）
    auto keyboardListener = EventListenerKeyboard::create();
    keyboardListener->onKeyReleased = [controller](EventKeyboard::KeyCode keyCode, Event*) {
        if (keyCode == EventKeyboard::KeyCode::KEY_U) {
            controller->undo();
        }
        };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(keyboardListener, this);

    return true;
}
*/
/*#include "HelloWorldScene.h"
#include "views/GameView.h"
#include "controllers/GameController.h"
#include "cocos2d.h"

using namespace cocos2d;

Scene* HelloWorld::createScene()
{
    // 创建空场景
    auto scene = Scene::create();

    // 创建 GameView 层（假定 GameView 有 create()）
    auto gameView = GameView::create();
    if (!gameView) {
        CCLOG("Error: Failed to create GameView");
        return scene;
    }


    // 将 gameView 加入场景
    scene->addChild(gameView);

    // 创建并绑定 controller 到 view（简单持有方式）
    auto controller = new GameController(gameView);
    // 保存指针到 view 的 user data（注意生命周期管理）
    gameView->setUserData(controller);

    // 找到关卡文件的实际路径（如果找不到会打印 warning）
    std::string levelRel = "levels/level1.json";
    std::string levelPath = FileUtils::getInstance()->fullPathForFilename(levelRel);
    if (levelPath.empty()) {
        CCLOG("Warning: level file not found by fullPathForFilename('%s'), using raw path", levelRel.c_str());
        levelPath = levelRel; // 仍然尝试用相对路径启动（GameController 内部要有校验）
    }
    else {
        CCLOG("Level path resolved: %s", levelPath.c_str());
    }

    // 启动游戏（若 startGame 中有路径检查，会打印更多信息）
    controller->startGame(levelPath);

    // 绑定 U 键用于撤销（把监听注册在 scene 上）
    auto keyboardListener = EventListenerKeyboard::create();
    keyboardListener->onKeyReleased = [controller](EventKeyboard::KeyCode keyCode, Event*) {
        if (keyCode == EventKeyboard::KeyCode::KEY_U) {
            controller->undo();
        }
        };
    scene->getEventDispatcher()->addEventListenerWithSceneGraphPriority(keyboardListener, scene);

    return scene;
}

bool HelloWorld::init()
{
    // 这里我们把 init 保持最小：HelloWorld 层可能根本不被使用（createScene 返回的 scene 中我们直接加入了 GameView）
    // 为兼容其他调用，保持一个基本的 init 实现
    if (!Layer::init()) return false;
    return true;
}
*/
#include "HelloWorldScene.h"
#include "views/GameView.h"
#include "controllers/GameController.h"
#include "cocos2d.h"

using namespace cocos2d;

Scene* HelloWorld::createScene()
{
    // standard createScene: create a scene and attach HelloWorld layer
    auto scene = Scene::create();
    auto layer = HelloWorld::create();
    scene->addChild(layer);
    return scene;
}

bool HelloWorld::init()
{
    // 在 HelloWorld::init() 开头或 AppDelegate::applicationDidFinishLaunching() 中
    Director::getInstance()->setClearColor(cocos2d::Color4F::BLACK);

    if (!Layer::init()) return false;

    // add a white background layer to ensure background isn't green from GL clear
    auto visibleSize = Director::getInstance()->getVisibleSize();
    auto origin = Director::getInstance()->getVisibleOrigin();
    auto bg = LayerColor::create(Color4B(255, 255, 255, 255),
        (GLsizei)visibleSize.width,
        (GLsizei)visibleSize.height);
    bg->setPosition(origin);
    // add at very low z so everything else is above it
    this->addChild(bg, -1000);

    // create GameView as a child (do NOT replace the whole scene)
    // Expect GameView has a create() method; if only createScene exists, you can adapt
    GameView* gameView = nullptr;
    // try to create via create() first
    gameView = GameView::create();
    if (!gameView) {
        // fallback: try to fetch GameView by creating its scene and extracting the layer (less common)
        CCLOG("Warning: GameView::create() returned null. Trying createScene fallback.");
        auto tmpScene = GameView::createScene();
        // try to find GameView child
        for (auto child : tmpScene->getChildren()) {
            gameView = dynamic_cast<GameView*>(child);
            if (gameView) break;
        }
    }

    if (!gameView) {
        CCLOG("Error: Could not create GameView. Aborting initialization.");
        return true; // still return true so app doesn't crash, but nothing will show
    }

    // add GameView centered
    gameView->setPosition(Vec2::ZERO);
    this->addChild(gameView, 0);

    // create controller and attach to the layer so it survives during the scene
    auto controller = new GameController(gameView);
    // store pointer in this layer's user data (simple lifetime handling)
    this->setUserData(controller);

    // levelPath: use relative resource path (not fullPath here; controller will call fullPathForFilename)
    std::string levelPath = "levels/level1.json";
    CCLOG("Starting game with level file (requested): %s", levelPath.c_str());
    controller->startGame(FileUtils::getInstance()->fullPathForFilename(levelPath));

    // bind U key to undo for testing
    auto keyboardListener = EventListenerKeyboard::create();
    keyboardListener->onKeyReleased = [controller](EventKeyboard::KeyCode keyCode, Event*) {
        if (keyCode == EventKeyboard::KeyCode::KEY_U) {
            controller->undo();
        }
        };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(keyboardListener, this);

    return true;
}




