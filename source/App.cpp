#include "App.h"
#ifdef APP

#include <cmath>
#include "Chrono.h"
#include "Scheduler.h"
#include "Assets.h"
#include "Render.h"
#include "EnemyManager.h"

App::App() : App("App", { 300, 400 }) {}

App::App(std::string windowName, Vector2 windowSize)
{
    m_pScheduler = new Scheduler();

    m_pRender = new Render(windowName, windowSize);
    m_pEnemyManager = new EnemyManager();

    m_Player.pAsset = new Asset();
    m_Player.pAsset->m_pShapes.push_back(new Geometry::Rectangle(Vector2(100, 100), BLUE, Vector2(0, 0), 0));
    m_Player.pAsset->m_pShapes.push_back(new Geometry::Circle(25, BLUE, Vector2(0, -50), 0));
    ASSET_MANAGER->AddAsset(m_Player.pAsset);

    m_Camera.target = { m_Player.position.x + 20.0f, m_Player.position.y + 20.0f };
    m_Camera.offset = { GetRenderWidth() / 2.0f, GetRenderHeight() / 2.0f };
    m_Camera.rotation = 0.0f;
    m_Camera.zoom = 1.0f;
}

App::~App()
{
    delete m_pRender;
    delete m_pEnemyManager;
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
    m_Camera.target = { m_Player.position.x, m_Player.position.y };

    m_Player.rotation = GetPlayerRotation();
}

void App::Draw()
{
    m_pRender->BeginDraw();
    BeginMode2D(m_Camera);

    m_pEnemyManager->Draw(m_pRender);
    m_pRender->Draw(m_Player.position, m_Player.rotation, m_Player.pAsset);

    EndMode2D();
    m_pRender->EndDraw();
}

void App::HandleInput()
{
    if(IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
        m_Player.position.y -= m_Player.speed.x * CHRONO->GetDeltaTime();
    if(IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
        m_Player.position.y += m_Player.speed.x * CHRONO->GetDeltaTime();
    if(IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
        m_Player.position.x -= m_Player.speed.y * CHRONO->GetDeltaTime();
    if(IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
        m_Player.position.x += m_Player.speed.y * CHRONO->GetDeltaTime();
}

float App::GetPlayerRotation()
{
    Vector2 mouseWorld = GetScreenToWorld2D(GetMousePosition(), m_Camera);
    Vector2 dir = mouseWorld - m_Player.position;

    return std::atan2f(dir.y, dir.x) * RAD2DEG;
}

#endif