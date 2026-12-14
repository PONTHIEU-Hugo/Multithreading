#include "Render.h"

#ifdef RENDER
#include <iostream>
#include "Assets.h"

Render::Render(std::string windowName) : Render(windowName, DEFAULT_WINDOW_SIZE) {}

Render::Render(std::string windowName, Vector2 windowSize)
{
    InitWindow(windowSize.x, windowSize.y, windowName.c_str());
}

Render::~Render()
{
    CloseWindow();
}

void Render::Draw(Vector2* rPos, float* rRot, Asset** pAssets, size_t size)
{
    // m_BM.Start();
    for(size_t i = 0; i < size; i++)
        Draw(rPos[i], rRot[i], pAssets[i]);
    // m_BM.Stop();
}

void Render::Draw(Vector2& rPos, float& rRot, Asset* pAsset)
{
    if(pAsset == nullptr)
    {
        std::cout << "Asset is nullptr, can't be drawn." << std::endl;
        return;
    }
    if(m_IsDrawing == false)
        BeginDraw();
    pAsset->Draw(rPos, rRot);
}

void Render::BeginDraw()
{
    if(m_IsDrawing == true) return;
    BeginDrawing();
    ClearBackground({ 118, 143, 91, 255 });
    m_IsDrawing = true;
}

void Render::EndDraw()
{
    if(m_IsDrawing == false) return;
    EndDrawing();
    m_IsDrawing = false;
}

#endif