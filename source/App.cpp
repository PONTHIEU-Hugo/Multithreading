#include "App.h"
#ifdef APP

#include <iostream>
#include "Chrono.h"
#include "Scheduler.h"
#include "Assets.h"
#include "Render.h"
#include "EnemyManager.h"
#include "Player.h"
#include "ColliderManager.h"
#include "ProjectileManager.h"

App::App() : App("App", { 300, 400 }) {}

App::App(std::string windowName, Vector2 windowSize)
{
    m_pScheduler = new Scheduler();
    m_pColliderManager = new ColliderManager(m_pScheduler);

    m_pRender = new Render(windowName, windowSize);
    m_pPlayer = new Player();
    m_pEnemyManager = new EnemyManager();
    m_pProjectileManager = new ProjectileManager();

    m_pCamera = m_pRender->GetCamera();
    m_pCamera->target = { m_pPlayer->m_Position.x + 20.0f, m_pPlayer->m_Position.y + 20.0f };
    m_pCamera->offset = { GetRenderWidth() / 2.0f, GetRenderHeight() / 2.0f };
    m_pCamera->rotation = 0.0f;
    m_pCamera->zoom = 1.0f;
}

App::~App()
{
    delete m_pRender;
    delete m_pEnemyManager;
    delete m_pColliderManager;
    delete m_pScheduler;
}

void App::Run()
{
    if(m_IsRunning == true) return;
    m_IsRunning = true;

    while(m_IsRunning == true && WindowShouldClose() == false)
    {
        CHRONO->Update();
        Update();
        
        Draw();
    }
}

void App::Update()
{
    
    HandleInput();

    // m_BM.Start();
    m_pEnemyManager->Update(m_pScheduler, m_pPlayer);
    // m_BM.Stop();

    m_pPlayer->Update();
    m_pPlayer->m_Rotation = Movement::LookTo(m_pPlayer->m_Position, GetScreenToWorld2D(GetMousePosition(), *m_pCamera));
    m_pProjectileManager->Update();
    m_pColliderManager->Update();
    m_pCamera->target = { m_pPlayer->m_Position.x, m_pPlayer->m_Position.y };
    m_pScheduler->WaitForEnd();

}

void App::Draw()
{
    m_pRender->BeginDraw();

    m_BM.Start();
    m_pEnemyManager->Draw(m_pRender, m_pScheduler);
    m_BM.Stop();

    m_pRender->Draw(m_pPlayer->m_Position, m_pPlayer->m_Rotation, m_pPlayer->m_pAsset);
        m_pProjectileManager->Draw(m_pRender);
    m_pRender->EndDraw();
}

void App::HandleInput()
{
    if(IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
        m_pPlayer->m_Position.y -= m_pPlayer->m_Speed.x * CHRONO->GetDeltaTime();
    if(IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
        m_pPlayer->m_Position.y += m_pPlayer->m_Speed.x * CHRONO->GetDeltaTime();
    if(IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
        m_pPlayer->m_Position.x -= m_pPlayer->m_Speed.y * CHRONO->GetDeltaTime();
    if(IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
        m_pPlayer->m_Position.x += m_pPlayer->m_Speed.y * CHRONO->GetDeltaTime();
    if (IsKeyDown(KEY_SPACE))
        m_pPlayer->Attack();
}

#endif