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

App::App() : App("App", { 300, 400 }) {}

App::App(std::string windowName, Vector2 windowSize)
{
    m_pScheduler = new Scheduler();

    m_pRender = new Render(windowName, windowSize);
    m_pEnemyManager = new EnemyManager();
    m_pColliderManager = new ColliderManager(m_pScheduler);
    m_pPlayer = new Player;

    ASSET_MANAGER->AddAsset(m_pPlayer->m_pAsset);

    m_Camera.target = { m_pPlayer->m_Position.x + 20.0f, m_pPlayer->m_Position.y + 20.0f };
    m_Camera.offset = { GetRenderWidth() / 2.0f, GetRenderHeight() / 2.0f };
    m_Camera.rotation = 0.0f;
    m_Camera.zoom = 1.0f;
}

App::~App()
{
    delete m_pRender;
    delete m_pEnemyManager;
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
    m_pPlayer->m_Rotation = Movement::LookTo(m_pPlayer->m_Position, GetScreenToWorld2D(GetMousePosition(), m_Camera));

    m_Camera.target = { m_pPlayer->m_Position.x, m_pPlayer->m_Position.y };
    m_pScheduler->WaitForEnd();
}

void App::Draw()
{
    
    m_pRender->BeginDraw();
    BeginMode2D(m_Camera);

    m_BM.Start();
    m_pEnemyManager->Draw(m_pRender);
    m_BM.Stop();

    m_pRender->Draw(m_pPlayer->m_Position, m_pPlayer->m_Rotation, m_pPlayer->m_pAsset);

    EndMode2D();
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