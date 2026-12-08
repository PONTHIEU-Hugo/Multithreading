#include "Assets.h"
#ifdef ASSETS

#include <rlgl.h>

// ASSET STRUCT
Asset::~Asset()
{
    for(size_t i = 0; i < m_pShapes.size(); i++)
        delete m_pShapes[i];
}

void Asset::Draw(Vector2& position, float& rotation) const
{
    rlPushMatrix();
    rlTranslatef(position.x, position.y, 0.f);
    rlRotatef(rotation, 0.f, 0.f, 1.f);

    for(Geometry::Shape* pShape : m_pShapes)
        pShape->Draw();
    
    rlPopMatrix();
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
}

#endif