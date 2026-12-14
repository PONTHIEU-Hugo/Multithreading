#include "Projectile.h"
#include "Assets.h"

#include "ColliderManager.h"

#ifdef PROJECTILE
Projectile::Projectile(Vector2 pos, Vector2 Dir,ColliderType type , int damage, float timer) : m_Position(pos), m_Direction(Dir)
{
	m_Position = pos;
	m_Direction = Dir;
	m_Timer = timer;

	m_pAsset = new Asset();
	m_pAsset->m_pShapes.push_back(new Geometry::Rectangle(m_Size, RED,m_Position, 0));
	m_pProjectileCollider = new ProjectileCollider(m_Position, m_Size, type,damage);
	
	ColliderManager::AddCollider((Collider*)m_pProjectileCollider);
}

void Projectile::Update()
{
	m_Timer -= DELTA_TIME_F;
}
#endif