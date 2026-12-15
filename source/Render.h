#ifndef RENDER
#define RENDER

#include "framework.h"
#include <string>
#include "Benchmark.h"

struct Asset;


class Render
{
private:
    static constexpr Vector2 DEFAULT_WINDOW_SIZE = {1920, 1080};
    static constexpr const char* SHADER_FOLDER = "shaders/";
    static constexpr size_t CHUNK_SIZE = 4096;

private:
    bool m_IsDrawing = false;
    Benchmark m_BM;

    Shader m_Shader;
    Material m_Material;
    Camera2D m_Camera = {};

public:
    Render(std::string windowName);
    Render(std::string windowName, Vector2 windowSize);
    ~Render();

    void Draw(Vector2* rPos, float* rRot, Asset** pAssets, size_t size);
    void Draw(Vector2& rPos, float& rRot, Asset* pAsset);

    void BeginDraw();
    void EndDraw();

    Vector3* Allocate(Asset* pAsset, size_t count);

    Camera2D* GetCamera() { return &m_Camera; }

private:
    void DrawMesh(const Asset* pAsset, const Shader& shader);
};

#endif