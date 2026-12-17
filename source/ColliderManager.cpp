#include "ColliderManager.h"
#include "ColliderManager.h"
#include "Task.h"
#include <iostream>

constexpr int MIN_CHUNK = 512;
constexpr int MAX_CHUNK = 1024;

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

	int chunkSize;
	if (m_CharactersColliders.Size()>= 1000)
		chunkSize = 1024;
	else
		chunkSize = 512;

	if (chunkSize > m_CharactersColliders.Size())
		for (int i = 0; i < m_ProjectilesColliders.Size(); i++)
		{
			ProjectileCollider* projectileCollider = m_ProjectilesColliders.Get(i);

			Task* pTask = new Task();
			pTask->SetMethod([projectileCollider,i, this]() {ThreadProjectile(projectileCollider,i,m_ProjectilesColliders.Size());});
			m_pScheduler->PushTask(pTask);
		}
	else
	{
		int chunkNumber = m_CharactersColliders.Size() / chunkSize;

		if (chunkSize % m_CharactersColliders.Size() != 0)
		{
			for (int i = 0;i < m_ProjectilesColliders.Size();i++)
			{
				ProjectileCollider* projectileCollider = m_ProjectilesColliders.Get(i);
				
				for (int i = 0; i < chunkNumber;i++)
				{
					int start = chunkNumber * i - i;
					int end = chunkNumber * (i + 1);
					Task* pTask = new Task();
					pTask->SetMethod([projectileCollider, i, start, end, this]() {ThreadProjectile(projectileCollider, start, end);});
					m_pScheduler->PushTask(pTask);
				}

				int start = chunkNumber * chunkSize;
				int end = m_CharactersColliders.Size() - 1;
				Task* pTask = new Task();
				pTask->SetMethod([projectileCollider, i, start, end, this]() {(projectileCollider, start, end);});
				m_pScheduler->PushTask(pTask);
			}
		}
		else
		{
			for (int i = 0;i < m_ProjectilesColliders.Size();i++)
			{
				ProjectileCollider* projectileCollider = m_ProjectilesColliders.Get(i);

				for (int i = 0; i < chunkNumber;i++)
				{
					int start = chunkNumber * i - i;
					int end = chunkNumber * (i + 1);
					Task* pTask = new Task();
					pTask->SetMethod([projectileCollider, i, start, end, this]() {ThreadProjectile(projectileCollider, start, end);});
					m_pScheduler->PushTask(pTask);
				}
			}
		}
	}
}
void ColliderManager::ThreadProjectile(ProjectileCollider* pCollider, int start, int end)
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