
#include "SplashScene.h"
#include "MainMenuScene.h"
#include "Definitions.h"


using namespace ax;

static int s_sceneID = 1000;

// Print useful error message instead of segfaulting when files are not there.
static void problemLoading(const char* filename)
{
    printf("Error while loading: %s\n", filename);
    printf(
        "Depending on how you compiled you might have to add 'Content/' in front of filenames in "
        "MainScene.cpp\n");
}

Scene* SplashScene::create()
{
    SplashScene* ret = new SplashScene();
    if (ret->init())
    {
        ret->autorelease();
        return ret;
    }
    else
    {
        AX_SAFE_DELETE(ret);
        return nullptr;
    }
}

// on "init" you need to initialize your instance
bool SplashScene::init()
{
    //////////////////////////////
    // 1. super init first
    if (!Scene::init())
    {
        return false;
    }

    auto visibleSize = _director->getVisibleSize();
    auto origin      = _director->getVisibleOrigin();
    auto safeArea    = _director->getSafeAreaRect();
    auto safeOrigin  = safeArea.origin;

    this->scheduleOnce(AX_SCHEDULE_SELECTOR(SplashScene::GotoMainScene), DISPLAY_TIME_SPLASH_SCENE);

    auto backgroundSprite = Sprite::create("intro_splash.png");
    backgroundSprite->setPosition(Point(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y));
    this->addChild(backgroundSprite);

    return true;
}

void SplashScene::GotoMainScene(float dt)
{
    auto scene = utils::createInstance<MainMenuScene>();
    Director::getInstance()->replaceScene(TransitionFade::create(TRANSITION_TIME,scene));
}

SplashScene::SplashScene()
{
    _sceneID = ++s_sceneID;
    AXLOGD("Scene: ctor: #{}", _sceneID);
}

SplashScene::~SplashScene()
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
