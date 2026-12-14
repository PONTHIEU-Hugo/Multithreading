#ifndef RENDER
#define RENDER

#include "framework.h"
#include <string>
#include "Benchmark.h"

struct Asset;

constexpr Vector2 DEFAULT_WINDOW_SIZE = {1920, 1080};

class Render
{
private:
    bool m_IsDrawing = false;
    Benchmark m_BM;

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