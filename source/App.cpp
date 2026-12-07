#include "App.h"
#ifdef APP

#include "Assets.h"
#include "Render.h"
#include "EnemyManager.h"

App::App() : App("App", { 300, 400 }) {}

App::App(std::string windowName, Vector2 windowSize)
{
    m_pRender = new Render(windowName, windowSize);
    m_pEnemyManager = new EnemyManager();

    m_Player.pAsset = new Asset();
    m_Player.pAsset->m_pShapes.push_back(new Geometry::Rectangle(Vector2(100, 100), Vector2(0, 0), RED));
    m_Player.pAsset->m_pShapes.push_back(new Geometry::Circle(25, Vector2(0, 50), BLUE));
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
        Update();
        
        Draw();
    }
}

void App::Update()
{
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
    if(IsKeyDown(KEY_Z) || IsKeyDown(KEY_UP))
        m_Player.position.y += 1;
    if(IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
        m_Player.position.y -= 1;
    if(IsKeyDown(KEY_Q) || IsKeyDown(KEY_LEFT))
        m_Player.position.x += 1;
    if(IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
        m_Player.position.x -= 1;

    m_Camera.target = { m_Player.position.x + 20, m_Player.position.y + 20 };
}

#endif