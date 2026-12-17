#include "ProjectileManager.h"
#include "Render.h"
#include <queue>
#ifdef PROJECTILEMANAGER

ProjectileManager* ProjectileManager::s_pInstance = nullptr;


ProjectileManager::ProjectileManager()
{
}

ProjectileManager* ProjectileManager::GetInstance()
{
    if (s_pInstance == nullptr)
        s_pInstance = new ProjectileManager();
    return s_pInstance;
}
void ProjectileManager::Release()
{
    if (s_pInstance != nullptr)
    {
        delete s_pInstance;
        s_pInstance = nullptr;
    }
}
void ProjectileManager::AddProjectile(Projectile* pCollider)
{
    s_pInstance->m_Projectiles.push_back(pCollider);
}
void ProjectileManager::Update()
{
    std::priority_queue<int> indexToDelete;
    for (int i = 0; i < m_Projectiles.size(); i++)
    {
        m_Projectiles[i]->Update();
        if (m_Projectiles[i]->m_Timer <= 0)
            indexToDelete.push(i);
        else if (m_Projectiles[i]->m_pProjectileCollider->m_EndProjectile)
            indexToDelete.push(i);
    }
    while (!indexToDelete.empty())
    {
        m_Projectiles[indexToDelete.top()]->m_pProjectileCollider->m_EndProjectile = true;
        delete m_Projectiles[indexToDelete.top()];
        m_Projectiles.erase(m_Projectiles.begin() + indexToDelete.top());
        indexToDelete.pop();
    }
}
void ProjectileManager::Draw(Render* pRender)
{
    float nullRot = 0;
    for (Projectile* p : m_Projectiles)
    {    
        pRender->Draw(p->m_Position, nullRot, p->m_pAsset);
    }
}
#endif