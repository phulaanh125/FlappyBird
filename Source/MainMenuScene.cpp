
#include "MainMenuScene.h"
#include "GameScene.h"
#include "Definitions.h"

using namespace ax;

static int s_sceneID = 1001;

bool MainMenuScene::init()
{
    if (!Scene::init())
    {
        return false;
    }

    auto visibleSize = _director->getVisibleSize();
    auto origin      = _director->getVisibleOrigin();
    auto safeArea    = _director->getSafeAreaRect();
    auto safeOrigin  = safeArea.origin;

    auto backgroundSprite = Sprite::create("main_screen.jpg");
    backgroundSprite->setPosition(Point(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y));

    auto titleSprite = Sprite::create("title.png");
    titleSprite->setPosition(Point(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y + 200));

    auto playBtn = MenuItemImage::create("playBtn-normal.png", "playBtn-clicked.png",
                                         AX_CALLBACK_1(MainMenuScene::goToGameScene, this));
    playBtn->setPosition(Point(visibleSize.width / 2 + origin.x, visibleSize.height / 4 + origin.y));
    playBtn->setScale(0.75);

    auto menu = Menu::create(playBtn, nullptr);
    menu->setPosition(Point::ZERO);

    this->addChild(titleSprite, 1);
    this->addChild(backgroundSprite);
    this->addChild(menu, 1);

    return true;
}

void MainMenuScene::goToGameScene(ax::Object* sender)
{
    // auto gameScene = utils::createInstance<GameScene>();
    auto gameScene = GameScene::createScene();
    Director::getInstance()->replaceScene(TransitionFade::create(TRANSITION_TIME, gameScene));
}

MainMenuScene::MainMenuScene()
{
    _sceneID = ++s_sceneID;
    AXLOGD("Scene: ctor: #{}", _sceneID);
}

MainMenuScene::~MainMenuScene()
{
    AXLOGD("~Scene: dtor: #{}", _sceneID);

    if (_touchListener)
        _eventDispatcher->removeEventListener(_touchListener);
    if (_keyboardListener)
        _eventDispatcher->removeEventListener(_keyboardListener);
    if (_mouseListener)
        _eventDispatcher->removeEventListener(_mouseListener);
    _sceneID = -1;
}
