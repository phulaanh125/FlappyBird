
#pragma once

#include "axmol/axmol.h"

class SplashScene : public ax::Scene
{
    enum class GameState
    {
        init = 0,
        update,
        pause,
        end,
        menu1,
        menu2,
    };

public:

    static Scene* create();

    bool init() override;
 

    

    SplashScene();
    ~SplashScene() override;

private:
    GameState _gameState                            = GameState::init;
    ax::EventListenerTouchAllAtOnce* _touchListener = nullptr;
    ax::EventListenerKeyboard* _keyboardListener    = nullptr;
    ax::EventListenerMouse* _mouseListener          = nullptr;
    int _sceneID                                    = 0;


    void GotoMainScene(float dt);

};
