#ifndef ASSETS
#define ASSETS

#include <vector>
#include <cstdint>
#include "Shape.h"

struct Asset
{
    std::vector<Geometry::Shape*> m_pShapes;

    ~Asset();
    void Draw(Vector2& position, float& rotation) const;
};

using ID = uint8_t;
constexpr uint8_t MAX_ASSET = 5;

class AssetManager
{
private:
    static AssetManager* pInstance;

private:
    Asset* m_pAsset[MAX_ASSET];
    ID m_AssetNumber = 0;

private:
    AssetManager();
    ~AssetManager();

public:
    static AssetManager* Get();
    static void Release();

    Asset* GetAsset(ID assetID);
    ID AddAsset(Asset* pAsset);
    ID CreateAsset();
    void DeleteAsset(ID assetID);
};


#define ASSET_MANAGER AssetManager::Get()
#define RELEASE_ASSET_MANAGER AssetManager::Release()

#endif