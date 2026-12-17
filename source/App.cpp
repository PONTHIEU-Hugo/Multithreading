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
        if(m_Started == true && m_pPlayer->m_HP == 0)
        {
            m_Started = false;
            std::this_thread::sleep_for(std::chrono::seconds(3));
        }

        CHRONO->Update();
        Update();
        
        Draw();
    }
}

void App::Update()
{
    HandleInput();

    if(m_Started == true && m_MenuBM.IsStarted() == false)
    {
        m_pEnemyManager->Update(m_pScheduler, m_pPlayer);
        m_GameBM.Mark("Update_Ennemies");

        m_pProjectileManager->Update();
        m_GameBM.Mark("Update_Projectile");
        
        m_pColliderManager->Update();
        m_GameBM.Mark("Update_Collider");

        m_pPlayer->Update();
        m_pPlayer->m_Rotation = Movement::LookTo(m_pPlayer->m_Position, GetScreenToWorld2D(GetMousePosition(), *m_pCamera));
        m_GameBM.Mark("Update_Player");

        m_pCamera->target = { m_pPlayer->m_Position.x, m_pPlayer->m_Position.y };
        m_GameBM.Mark("Update_Camera");
    }

    m_pScheduler->WaitForEnd();
    if(m_Started == true && m_MenuBM.IsStarted() == false)
    {
        m_GameBM.Mark("Update_Scheduler End");
        m_GameBM.Stop();
    }
    else
    {
        m_MenuBM.Mark("Update_Scheduler End");
        m_MenuBM.Stop();
    }
}

void App::Draw()
{
    m_pRender->BeginDraw();

    if(m_Started == true && m_MenuBM.IsStarted() == false)
    {
        m_pEnemyManager->Draw(m_pRender, m_pScheduler);
        m_GameBM.Mark("Draw_Ennemies");
    
        m_pProjectileManager->Draw(m_pRender);
        m_GameBM.Mark("Draw_Ennemies");
        
        m_pPlayer->Draw(m_pRender);
        m_GameBM.Mark("Draw_Ennemies");
    }
    else
    {
        const char* text = "Press ENTER to start";
        int fontSize = 100;
        DrawText(
            text, 
            (GetScreenWidth() - MeasureText(text, fontSize)) * 0.5f, 
            (GetScreenHeight() - fontSize) * 0.5f, 
            fontSize, 
            BLACK);
        m_MenuBM.Mark("Draw_Text");
    }

    m_pRender->EndDraw();
    m_pScheduler->WaitForEnd();
    if(m_Started == true && m_MenuBM.IsStarted() == false)
    {
        m_GameBM.Mark("Draw_Scheduler End");
        m_GameBM.Stop();
    }
    else
    {
        m_MenuBM.Mark("Draw_Scheduler End");
        m_MenuBM.Stop();
    }
}

void App::HandleInput()
{
    if(m_Started == true && m_MenuBM.IsStarted() == false)
    {
        m_GameBM.Start();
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
        if (IsKeyDown(KEY_E))
            m_pPlayer->SpecialAttack();
        m_GameBM.Mark("Input");
    }
    else
    {
        m_MenuBM.Start();
        if(IsKeyDown(KEY_ENTER))
            Init();
        m_MenuBM.Mark("Input");
    }
}

void App::Init()
{
    m_pColliderManager->Release();
    m_pColliderManager = new ColliderManager(m_pScheduler);

    ProjectileManager::Release();;
    m_pProjectileManager = ProjectileManager::GetInstance();

    m_pEnemyManager->Init();
    m_pPlayer->Init();

    m_Started = true;
}

#endif