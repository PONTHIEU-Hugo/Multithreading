#ifndef APP
#define APP

#include "framework.h"
#include <string>
#include "Benchmark.h"

class Benchmark;
class Render;
class EnemyManager;
class Scheduler;
class ColliderManager;
class ProjectileManager;
class Player;

class App
{
private:
    bool m_IsRunning                            = false;
    bool m_Started                              = false;
    Benchmark m_GameBM;
    Benchmark m_MenuBM;

    Scheduler* m_pScheduler                     = nullptr;

    Render* m_pRender                           = nullptr;
    EnemyManager* m_pEnemyManager               = nullptr;
    ColliderManager* m_pColliderManager         = nullptr;
    ProjectileManager* m_pProjectileManager     = nullptr;
    Camera2D* m_pCamera                         = nullptr;
    Player* m_pPlayer                           = nullptr;

public:
    App();
    App(std::string windowName, Vector2 windowSize);
    ~App();

    void Run();

private:
    void Update();
    void Draw();
    void HandleInput();

    void Init();
};

#endif