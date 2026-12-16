#include "ColliderManager.h"
#include "ColliderManager.h"
#include "Task.h"
#include <iostream>


#ifdef COLLIDERMANAGER
ColliderManager* ColliderManager::s_pInstance = nullptr;

ColliderManager::ColliderManager()
{
	if (s_pInstance == nullptr)
		s_pInstance = this;
}

ColliderManager::ColliderManager(Scheduler* scheduler)
{
	m_pScheduler = scheduler;
	if (s_pInstance == nullptr)
		s_pInstance = this;
}

ColliderManager* ColliderManager::GetInstance()
{
	if (s_pInstance == nullptr) 
		s_pInstance = new ColliderManager();
	return s_pInstance;
}
void ColliderManager::Release()
{
	if (s_pInstance != nullptr)
	{
		delete s_pInstance;
		s_pInstance = nullptr;
	}
}
void ColliderManager::AddCharacterCollider(CharacterCollider* pCollider)
{
	s_pInstance->m_CharactersColliders.Push_Back(pCollider);
}
void ColliderManager::AddProjectilesCollider(ProjectileCollider* pCollider)
{
	s_pInstance->m_ProjectilesColliders.Push_Back(pCollider);

}
void ColliderManager::Update()
{
	UpdateColliders();
	UpdateCollisions();
}
void ColliderManager::UpdateColliders()
{
	std::vector<int> ProjIndex;
	std::vector<int> CharIndex;

	for (int i = 0; i < m_ProjectilesColliders.Size(); i++)
	{
		ProjectileCollider* c = m_ProjectilesColliders.Get(i);

		c->Update();

		if (c == nullptr)
			ProjIndex.push_back(i);

		if (c->CheckProjectile())
			ProjIndex.push_back(i);
	}
	for (int i = 0; i < m_CharactersColliders.Size(); i++)
	{
		CharacterCollider* c = (CharacterCollider*)m_CharactersColliders.Get(i);

		c->Update();
		if (c == nullptr)
			CharIndex.push_back(i);

		if (c->m_IsDead)
			CharIndex.push_back(i);
	}
	if (!ProjIndex.empty())
	{
		std::priority_queue projQueu(ProjIndex.begin(), ProjIndex.end());
		while (!projQueu.empty())
		{
			m_ProjectilesColliders.Erase(projQueu.top());
			projQueu.pop();
		}
	}
	if (!CharIndex.empty())
	{
		std::priority_queue charQueu(CharIndex.begin(), CharIndex.end());
		while (!charQueu.empty())
		{
			m_CharactersColliders.Erase(charQueu.top());
			charQueu.pop();
		}
	}
}

void ColliderManager::UpdateCollisions()
{
	if (m_pScheduler == nullptr)
		return;

	for (int i = 0; i < m_ProjectilesColliders.Size(); i++)
	{
		ProjectileCollider* projectileCollider = m_ProjectilesColliders.Get(i);

		Task* pTask = new Task();
		pTask->SetMethod([projectileCollider,this]() {ThreadProjectile(projectileCollider);});
		m_pScheduler->PushTask(pTask);
	}
}
void ColliderManager::ThreadProjectile(ProjectileCollider* pCollider)
{
 	for (int i = 0; i < m_CharactersColliders.Size(); i++)
	{
		CharacterCollider* c = m_CharactersColliders.Get(i);
		if (pCollider->type == ColliderType::ENNEMIES_ATTACK_BOX && c->type == ColliderType::ENNEMIES_BOX)
			continue;
		else if (pCollider->type == ColliderType::PLAYER_ATTACK_BOX && c->type == ColliderType::PLAYER_BOX)
			continue;

		if (CheckCollisionBoxes(pCollider->m_bbox, c->m_bbox))
			ApplyColision(pCollider, i);
	}
}
void ColliderManager::ApplyColision(ProjectileCollider* pCollider, int c2)
{
	CharacterCollider* characterC = m_CharactersColliders.Get(c2);;
	
	pCollider->m_EndProjectile = true;
	Task* pTask = new Task();
	pTask->SetMethod([characterC, pCollider]() {characterC->m_HPfunction(pCollider->m_Damage); });
	m_pScheduler->PushTask(pTask);
}
#endif