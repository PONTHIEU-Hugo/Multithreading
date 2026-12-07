#include "EnemyManager.h"

#ifdef ENEMY_MANAGER
#include <iostream>
#include <algorithm>
#include <iterator>
#include "Render.h"
#include "Assets.h"

EnemyManager::EnemyManager()
{
    std::fill(m_pAssets, &m_pAssets[MAX_ENEMY], nullptr);
    std::fill(m_Status, &m_Status[MAX_ENEMY], ENEMY_STATUS::DEAD);

    // TODO: Create Enemies assets
    Asset* pAssetCAC = new Asset();
    pAssetCAC->m_pShapes.push_back(new Geometry::Circle(30.f, RED, {0, 0}, 0));
    pAssetCAC->m_pShapes.push_back(new Geometry::Rectangle({10, 20}, GRAY, {25, 0}, 45));
    ASSET_MANAGER->AddAsset(pAssetCAC);

    m_Positions[0] = {200, 0};
    m_pAssets[0] = pAssetCAC;
    m_Status[0] = ENEMY_STATUS::MOVE;
    m_Alive++;
}

EnemyManager::~EnemyManager()
{
    for(uint16_t i = 0; i < MAX_ENEMY; i++)
        delete m_pAssets[i];
}

void EnemyManager::Update()
{
    // TODO: Update Enemies
}

void EnemyManager::Draw(Render *pRender)
{
    if(pRender == nullptr)
    {
        std::cout << "No render for Enemy Manager drawing" << std::endl;
        return;
    }
    pRender->Draw(m_Positions, m_Rotations, m_pAssets, m_Alive);
}

#endif