#ifndef ASSETS
#define ASSETS

#include "framework.h"
#include <vector>
#include <cstdint>
#include "Shape.h"

class Render;

struct Asset
{
private:
    std::vector<Geometry::Shape*> m_pShapes;
    Mesh m_Mesh = {};
    std::vector<Vector3> m_Transforms;
    size_t m_TransformNumber = 0;

    uint32_t m_VboId = 0;

public:
    Asset() = default;
    void Build();
    void AddShape(Geometry::Shape* pShape);
    void PopLast();
    ~Asset();

    Asset(const Asset&) = delete;
    Asset& operator=(const Asset&) = delete;

private:
    friend Render;
};

using ID = uint8_t;
constexpr uint8_t MAX_ASSET = 10;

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

    Asset** GetAssets() { return m_pAsset; }
};

#define ASSET_MANAGER AssetManager::Get()
#define RELEASE_ASSET_MANAGER AssetManager::Release()

#endif