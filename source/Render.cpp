#include "Render.h"

#ifdef RENDER
#include <iostream>
#include <cmath>
#include "Assets.h"

// For Draw Mesh Instanced
#include <rlgl.h>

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

    Allocate(pAsset, 1)[0] = { rPos.x, rPos.y, rRot * DEG2RAD };
}

void Render::BeginDraw()
{
    if(m_IsDrawing == true) return;

    AssetManager* pAssets = ASSET_MANAGER;
    size_t i = 0;
    Asset* pAsset = pAssets->GetAsset(i);
    while(pAsset != nullptr)
    {
        pAsset->m_TransformNumber = 0;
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
        if(pAsset->m_TransformNumber > 0)
            DrawMesh(pAsset, m_Shader);
        i++;
        pAsset = pAssets->GetAsset(i);
    }

    EndMode2D();
    EndDrawing();
    m_IsDrawing = false;
}

Vector3* Render::Allocate(Asset *pAsset, size_t count)
{
    size_t total = pAsset->m_TransformNumber + count;

    bool recreate = false;
    size_t newSize = total;
    if(pAsset->m_Transforms.size() < total)
    {
        newSize = pAsset->m_TransformNumber + CHUNK_SIZE * (count / CHUNK_SIZE + 1);
        pAsset->m_Transforms.resize(newSize);
        recreate = true;
    }
    if(pAsset->m_VboId == 0)
        recreate = true;

    const int transformLoc = m_Shader.locs[SHADER_LOC_MATRIX_MODEL];
    if(newSize <= 0 || pAsset->m_Mesh.vaoId == 0 || transformLoc < 0)
        recreate = false;

    if(recreate == true)
    {
        rlEnableVertexArray(pAsset->m_Mesh.vaoId);
        rlUnloadVertexBuffer(pAsset->m_VboId);
        pAsset->m_VboId = rlLoadVertexBuffer(pAsset->m_Transforms.data(), static_cast<int>(pAsset->m_Transforms.size() * sizeof(float3)), true);
            
        const unsigned int loc = static_cast<unsigned int>(transformLoc);
        rlEnableVertexAttribute(loc);
        rlSetVertexAttribute(loc, 3, RL_FLOAT, false, sizeof(Vector3), 0);
        rlSetVertexAttributeDivisor(loc, 1);

        rlDisableVertexArray();
        rlDisableVertexBuffer();
    }
    pAsset->m_TransformNumber = total;

    return pAsset->m_Transforms.data() + (total - count);
}

// Draw multiple mesh instances with material and different transforms
void Render::DrawMesh(const Asset* pAsset, const Shader& shader)
{
    const int transformLoc = shader.locs[SHADER_LOC_MATRIX_MODEL];
    if(pAsset->m_TransformNumber <= 0 || pAsset->m_Mesh.vaoId == 0 || transformLoc < 0)
        return;

    rlEnableShader(shader.id);

    // MVP = transform (push/pop) * modelview (caméra 2D) * projection
    const Matrix matModelView = MatrixMultiply(rlGetMatrixTransform(), rlGetMatrixModelview());
    const Matrix mvp = MatrixMultiply(matModelView, rlGetMatrixProjection());
    rlSetUniformMatrix(shader.locs[SHADER_LOC_MATRIX_MVP], mvp);

    rlEnableVertexArray(pAsset->m_Mesh.vaoId);

    rlUpdateVertexBuffer(pAsset->m_VboId, pAsset->m_Transforms.data(), static_cast<int>(pAsset->m_TransformNumber * sizeof(float3)), 0);
    
    // Dessin instancié (mesh sans indices)
    rlDrawVertexArrayInstanced(0, pAsset->m_Mesh.vertexCount, pAsset->m_TransformNumber);

    rlDisableVertexArray();
    rlDisableShader();
}

#endif