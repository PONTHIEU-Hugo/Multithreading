#include "Assets.h"
#ifdef ASSETS

#include <rlgl.h>
#include <cstring>

void Asset::Build()
{
    if(m_VboId != 0)
    {
        rlUnloadVertexBuffer(m_VboId);
        m_VboId = 0;
    }

    if(m_Mesh.vaoId > 0)
    {
        UnloadMesh(m_Mesh);
        m_Mesh = {};
    }

    AVector<Geometry::Vertex> triangles;
    m_Mesh.triangleCount = 0;
    for(size_t i = 0; i < m_pShapes.size(); i++)
        m_Mesh.triangleCount += m_pShapes[i]->PushTriangles(triangles);
        
    m_Mesh.vertexCount = m_Mesh.triangleCount * 3;
    m_Mesh.vertices = (float*)MemAlloc(m_Mesh.vertexCount * sizeof(Vector3));
    m_Mesh.colors = (unsigned char*)MemAlloc(m_Mesh.vertexCount * sizeof(Color));

    Geometry::Vertex* pVertices = triangles.Data();
    for(size_t i = 0; i < triangles.Size(); i++)
    {
        m_Mesh.vertices[i * 3] = pVertices[i].pos.x;
        m_Mesh.vertices[i * 3 + 1] = pVertices[i].pos.y;
        m_Mesh.vertices[i * 3 + 2] = 0;
        
        m_Mesh.colors[i * 4] = pVertices[i].col.r;
        m_Mesh.colors[i * 4 + 1] = pVertices[i].col.g;
        m_Mesh.colors[i * 4 + 2] = pVertices[i].col.b;
        m_Mesh.colors[i * 4 + 3] = pVertices[i].col.a;
    }
    UploadMesh(&m_Mesh, false);
}

void Asset::AddShape(Geometry::Shape *pShape)
{
    m_pShapes.push_back(pShape);
    Build();
}

void Asset::PopLast()
{
    if(m_VboId != 0)
    {
        rlUnloadVertexBuffer(m_VboId);
        m_VboId = 0;
    }

    if(m_Mesh.vaoId > 0)
    {
        UnloadMesh(m_Mesh);
        m_Mesh = {};
    }

    m_pShapes.pop_back();
    AVector<Geometry::Vertex> triangles;
    m_Mesh.triangleCount = 0;
    for(size_t i = 0; i < m_pShapes.size(); i++)
        m_Mesh.triangleCount += m_pShapes[i]->PushTriangles(triangles);
        
    m_Mesh.vertexCount = m_Mesh.triangleCount * 3;
    m_Mesh.vertices = (float*)MemAlloc(m_Mesh.vertexCount * sizeof(Vector3));
    m_Mesh.colors = (unsigned char*)MemAlloc(m_Mesh.vertexCount * sizeof(Color));

    Geometry::Vertex* pVertices = triangles.Data();
    for(size_t i = 0; i < triangles.Size(); i++)
    {
        m_Mesh.vertices[i * 3] = pVertices[i].pos.x;
        m_Mesh.vertices[i * 3 + 1] = pVertices[i].pos.y;
        m_Mesh.vertices[i * 3 + 2] = 0;
        
        m_Mesh.colors[i * 4] = pVertices[i].col.r;
        m_Mesh.colors[i * 4 + 1] = pVertices[i].col.g;
        m_Mesh.colors[i * 4 + 2] = pVertices[i].col.b;
        m_Mesh.colors[i * 4 + 3] = pVertices[i].col.a;
    }
    UploadMesh(&m_Mesh, false);
}

// ASSET STRUCT
Asset::~Asset()
{
    if(m_Mesh.vaoId > 0)
        UnloadMesh(m_Mesh);

    rlUnloadVertexBuffer(m_VboId);

    for(size_t i = 0; i < m_pShapes.size(); i++)
        delete m_pShapes[i];
}

// ASSET MANAGER
AssetManager* AssetManager::pInstance = nullptr;

AssetManager::AssetManager() { std::fill(m_pAsset, &m_pAsset[MAX_ASSET], nullptr); }
AssetManager::~AssetManager()
{
    for(ID i = 0; i < MAX_ASSET; i++)
        delete m_pAsset[i];
}

AssetManager * AssetManager::Get()
{
    if(pInstance == nullptr)
        pInstance = new AssetManager();
    return pInstance;
}

void AssetManager::Release()
{
    if(pInstance != nullptr)
        delete pInstance;
    pInstance = nullptr;
}

Asset * AssetManager::GetAsset(ID assetID) { return assetID >= m_AssetNumber ? nullptr : m_pAsset[assetID]; }

ID AssetManager::AddAsset(Asset * pAsset)
{
    if(m_AssetNumber == MAX_ASSET) return 255;
    m_pAsset[m_AssetNumber] = pAsset;
    m_AssetNumber++;
    return m_AssetNumber - 1;
}

ID AssetManager::CreateAsset()
{
    if(m_AssetNumber == MAX_ASSET) return 255;
    m_pAsset[m_AssetNumber] = new Asset();
    m_AssetNumber++;
    return m_AssetNumber - 1;
}

void AssetManager::DeleteAsset(ID assetID)
{
    if(assetID >= m_AssetNumber) return;
    delete m_pAsset[assetID];
    m_pAsset[assetID] = nullptr;
}

#endif