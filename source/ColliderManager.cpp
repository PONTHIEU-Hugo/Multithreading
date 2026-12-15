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
void ColliderManager::AddCollider(Collider* pCollider)
{
	s_pInstance->m_Colliders.Push_Back(pCollider);

}
void ColliderManager::Update()
{
	UpdateColliders();
	UpdateCollisions();
}
void ColliderManager::UpdateColliders()
{
	for (int i = 0 ; i < m_Colliders.Size(); i++)
	{
		Collider* c = m_Colliders.Get(i);

		if (c == nullptr)
		{
			PushIndexToErase(i);
		}

		c->Update();

		 if (c->IsAPojectile)
		{
			ProjectileCollider* projectileC = (ProjectileCollider*)c;
			if (projectileC->CheckProjectile())
				PushIndexToErase(i);
		}
		else if (!c->IsAPojectile)
		{
			CharacterCollider* CharacterC = (CharacterCollider*)c;
			if (CharacterC->m_IsDead)
				PushIndexToErase(i);
		}
	}
	while (!m_IndexToErase.empty())
	{
		m_Colliders.Erase(m_IndexToErase.top());
		m_indexVerif.erase(m_IndexToErase.top());
		m_IndexToErase.pop();
	}
}

void ColliderManager::UpdateCollisions()
{
	if (m_pScheduler == nullptr)
		return;

	for (int i = 0; i < m_Colliders.Size(); i++)
	{
		Collider* c1 = m_Colliders.Get(i);
		for (int j = i+1; j < m_Colliders.Size(); j++)
		{
			Collider* c2 = m_Colliders.Get(j);

			if (c1->type == ColliderType::ENNEMIES_ATTACK_BOX && c2->type == ColliderType::ENNEMIES_BOX)
				continue;
			else if (c1->type == ColliderType::ENNEMIES_BOX && c2->type == ColliderType::ENNEMIES_ATTACK_BOX)
				continue;
			else if (c1->type == ColliderType::PLAYER_ATTACK_BOX && c2->type == ColliderType::PLAYER_BOX)
				continue;
			else if (c1->type == ColliderType::PLAYER_BOX && c2->type == ColliderType::PLAYER_ATTACK_BOX)
				continue;

			if (CheckCollisionBoxes(c1->m_bbox, c2->m_bbox))
			{
				if (c1->IsAPojectile && c2->IsAPojectile)
					continue;
				else if (!c1->IsAPojectile && !c2->IsAPojectile)
					continue;
				else
					ApplyColision(i,j);
			}
		}
	}
}

void ColliderManager::PushIndexToErase(int index)
{
	if (m_indexVerif.find(index) == m_indexVerif.end())
	{
		m_IndexToErase.push(index);
		m_indexVerif.insert(index);
	}
}

void ColliderManager::ApplyColision(int c1,int c2)
{
	CharacterCollider* characterC = nullptr;
	ProjectileCollider* projectileC = nullptr ;
	
	if (m_Colliders.Get(c1)->IsAPojectile)
	{
		 characterC = (CharacterCollider*)m_Colliders.Get(c2);
		 projectileC = (ProjectileCollider*)m_Colliders.Get(c1);
		 PushIndexToErase(c1);
	}
	else
	{
		characterC = (CharacterCollider*)m_Colliders.Get(c1);
		projectileC = (ProjectileCollider*)m_Colliders.Get(c2);
		PushIndexToErase(c2);
	}
	Task* pTask = new Task();
	pTask->SetMethod([characterC, projectileC]() {characterC->m_HPfunction(projectileC->m_Damage); });
	m_pScheduler->PushTask(pTask);
}
#endif