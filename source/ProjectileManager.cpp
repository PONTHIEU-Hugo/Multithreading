#include "ProjectileManager.h"
#include "Render.h"
#include <queue>
#ifdef PROJECTILEMANAGER

ProjectileManager* ProjectileManager::s_pInstance = nullptr;


ProjectileManager::ProjectileManager()
{
	if (s_pInstance == nullptr)
		s_pInstance = this;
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
void ProjectileManager::AddCollider(Projectile pCollider)
{
	s_pInstance->m_Projectiles.push_back(pCollider);
}
void ProjectileManager::Update()
{
	std::priority_queue<int> IndexToDelete;
	for (int i = 0; i < m_Projectiles.size(); i++)
	{
		m_Projectiles[i].Update();
		if (m_Projectiles[i].m_Timer <= 0)
			IndexToDelete.push(i);
	}
	while (!IndexToDelete.empty())
	{
		m_Projectiles.erase(m_Projectiles.begin() + IndexToDelete.top());
		IndexToDelete.pop();
	}
}
void ProjectileManager::Draw(Render* pRender)
{
	float nullRot = 0;
	for (Projectile& p : m_Projectiles)
	{	
		pRender->Draw(p.m_Position, nullRot, p.m_pAsset);
	}
}
#endif