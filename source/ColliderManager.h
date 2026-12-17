#ifndef COLLIDERMANAGER
#define COLLIDERMANAGER
#include "framework.h"
#include <functional>
#include "Chrono.h"
#include "AVector.h"
#include "Collider.h"
#include "Scheduler.h"
#include <queue>
#include <unordered_set>
class ColliderManager
{
private:
	static ColliderManager* s_pInstance ;
	AVector<CharacterCollider*> m_CharactersColliders;
	AVector<ProjectileCollider*> m_ProjectilesColliders;

	Scheduler* m_pScheduler = nullptr;
public:
	ColliderManager();
	ColliderManager(Scheduler* scheduler);
	static ColliderManager* GetInstance();
	void AddScheduler(Scheduler* scheduler) { m_pScheduler = scheduler; }
	static void Release();
	static void AddCharacterCollider(CharacterCollider* pCollider);
	static void AddProjectilesCollider(ProjectileCollider* pCollider);
	void Update();
	void UpdateColliders();
	void UpdateCollisions();
	void ThreadProjectile(ProjectileCollider* pCollider, int start, int end);
	void ApplyColision(ProjectileCollider* pCollider, int c2);
};

#endif