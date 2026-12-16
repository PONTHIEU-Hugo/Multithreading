#include "Projectile.h"
#include "Assets.h"

#include "ColliderManager.h"

#ifdef PROJECTILE
Projectile::Projectile(Vector2 pos, Vector2 size, Vector2 Dir, float timer) 
{
	m_Position = pos;
	m_Size = size;
	m_Direction = Dir;
	m_Timer = timer;

	m_pAsset = new Asset();
	m_pAsset->AddShape(new Geometry::Rectangle(m_Size, RED,Vector2(0,0), 0));
	ASSET_MANAGER->AddAsset(m_pAsset);

}

void Projectile::CreateDirection(Vector2 Dir)
{
	m_Direction = { m_Position.x + Dir.x , m_Position.y + Dir.y };

	Vector2Normalize(m_Direction);
}

void Projectile::CreateCollider(ColliderType type, int damage)
{
	m_pProjectileCollider = new ProjectileCollider(m_Position, m_Size, type, damage);

	ColliderManager::AddProjectilesCollider(m_pProjectileCollider);
}

void Projectile::Update()
{
	if (m_Direction.x =! 0 && m_Direction.y != 0)
		m_Position += m_Direction + Vector2{ DELTA_TIME_F * 3 , DELTA_TIME_F * 3 };

	m_Timer -= DELTA_TIME_F;
}
#endif