#include "Render.h"

#ifdef RENDER
#include <iostream>
#include <cmath>
#include "Assets.h"

Render::Render(std::string windowName) : Render(windowName, DEFAULT_WINDOW_SIZE) {}

Render::Render(std::string windowName, Vector2 windowSize)
{
    InitWindow(windowSize.x, windowSize.y, windowName.c_str());

    const std::string shaderDir = std::string(GetApplicationDirectory()) + SHADER_FOLDER;
    const std::string vsPath = shaderDir + "MeshShader.vs";
    const std::string fsPath = shaderDir + "MeshShader.fs";

    m_Shader = LoadShader(vsPath.c_str(), fsPath.c_str());
    m_Material = LoadMaterialDefault();
    
    m_Shader.locs[SHADER_LOC_MATRIX_MODEL] = GetShaderLocationAttrib(m_Shader, "transform");
    m_Material.shader = m_Shader;
}

Render::~Render()
{
    RELEASE_ASSET_MANAGER;

    UnloadMaterial(m_Material);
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
    float rad = rRot * DEG2RAD;
    float cosi = std::cos(rad);
    float sinu = std::sin(rad);
    Allocate(pAsset, 1)[0] = Matrix{
        cosi,   -sinu,  0.f,  rPos.x,
        sinu,   cosi,   0.f,  rPos.y,
        0.f,    0.f,    1.f,  0.f,
        0.f,    0.f,    0.f,  1.f
    };
}

void Render::BeginDraw()
{
    if(m_IsDrawing == true) return;

    AssetManager* pAssets = ASSET_MANAGER;
    size_t i = 0;
    Asset* pAsset = pAssets->GetAsset(i);
    while(pAsset != nullptr)
    {
        pAsset->m_MatrixNumber = 0;
        i++;
        pAsset = pAssets->GetAsset(i);
    }

    BeginDrawing();
    ClearBackground({ 118, 143, 91, 255 });
    m_IsDrawing = true;
}

void Render::EndDraw()
{
    if(m_IsDrawing == false) return;
    BeginMode2D(m_Camera);

    AssetManager* pAssets = ASSET_MANAGER;
    size_t i = 0;
    Asset* pAsset = pAssets->GetAsset(i);
    while(pAsset != nullptr)
    {
        if(pAsset->m_MatrixNumber > 0)
            DrawMeshInstanced(pAsset->m_Mesh, m_Material, pAsset->m_Matrix.data(), static_cast<int>(pAsset->m_MatrixNumber));
        i++;
        pAsset = pAssets->GetAsset(i);
    }

    EndMode2D();
    EndDrawing();
    m_IsDrawing = false;
}

Matrix* Render::Allocate(Asset *pAsset, size_t count)
{
    size_t total = pAsset->m_MatrixNumber + count;
    if(pAsset->m_Matrix.size() < total)
        pAsset->m_Matrix.resize(total);
    pAsset->m_MatrixNumber = total;

    return pAsset->m_Matrix.data() + (total - count);
}

#endif