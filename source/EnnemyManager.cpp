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