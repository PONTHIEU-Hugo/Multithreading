#ifndef APP
#define APP

#include "framework.h"
#include <string>
#include "Player.h"

class Render;
class EnemyManager;

class App
{
private:
    bool m_IsRunning = false;
    Render* m_pRender = nullptr;
    EnemyManager* m_pEnemyManager;

    Camera2D m_Camera = { 0 };
    Player m_Player;

public:
    App();
    App(std::string windowName, Vector2 windowSize);
    ~App();

    void Run();

private:
    void Update();
    void Draw();
    void HandleInput();
};

#endif