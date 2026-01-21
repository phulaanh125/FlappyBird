
#pragma once

#include "axmol/axmol.h"

class GameScene : public ax::Scene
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
    bool init() override;

    static ax::Scene* createScene();

    GameScene();
    ~GameScene() override;

private:
    GameState _gameState                            = GameState::init;
    ax::EventListenerTouchAllAtOnce* _touchListener = nullptr;
    ax::EventListenerKeyboard* _keyboardListener    = nullptr;
    ax::EventListenerMouse* _mouseListener          = nullptr;
    int _sceneID                                    = 0;

    void setPhysicWorld(ax::PhysicsWorld* world) { sceneWorld = world; }
    ax::PhysicsWorld* sceneWorld;
};
