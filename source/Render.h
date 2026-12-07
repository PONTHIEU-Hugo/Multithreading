#ifndef RENDER
#define RENDER

#include "framework.h"
#include <string>

struct Asset;

class Render
{
private:
    Vector2 m_WindowSize = { 1920, 1080 };
    bool m_IsDrawing = false;

public:
    Render(std::string windowName);
    Render(std::string windowName, Vector2 windowSize);
    ~Render();

    void Draw(Vector2* rPos, float* rRot, Asset** pAssets, size_t size);
    void Draw(Vector2& rPos, float& rRot, Asset* pAsset);

    void BeginDraw();
    void EndDraw();
};

#endif