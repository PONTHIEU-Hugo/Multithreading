#ifndef COLLIDERMANAGER
#define COLLIDERMANAGER
#include "framework.h"
#include <functional>
#include "Chrono.h"
#include "AVector.h"
#include "Collider.h"
#include "Scheduler.h"
#include <queue>
class ColliderManager
{
private:
	static ColliderManager* s_pInstance ;
	AVector<Collider*> m_Colliders;
	std::priority_queue<int> m_IndexToErase;
	Scheduler* m_pScheduler = nullptr;
public:
	ColliderManager();
	ColliderManager(Scheduler* scheduler);
	static ColliderManager* GetInstance();
	void AddScheduler(Scheduler* scheduler) { m_pScheduler = scheduler; }
	static void Release();
	static void AddCollider(Collider* pCollider);
	void Update();
	void UpdateColliders();
	void UpdateCollisions();
	void ApplyColision(int c1, int c2);
};

#endif