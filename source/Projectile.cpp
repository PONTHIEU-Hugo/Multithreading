#include "Projectile.h"
#include "Assets.h"

#include "ColliderManager.h"

#ifdef PROJECTILE
Projectile::Projectile(Vector2 pos, Vector2 size,Asset* pAsset, Vector2 Dir, float timer) 
{
    m_Position = pos;
    m_Size = size;
    m_Direction = Dir;
    m_Timer = timer;

    m_pAsset = pAsset;
}

void Projectile::CreateDirection(Vector2 enemyPos)
{
    m_Direction = { enemyPos.x - m_Position.x, enemyPos.y - m_Position.y };

    m_Direction = Vector2Normalize(m_Direction);
}

void Projectile::CreateCollider(ColliderType type, int damage)
{
    m_pProjectileCollider = new ProjectileCollider(m_Position, m_Size, type, damage);

    ColliderManager::AddProjectilesCollider(m_pProjectileCollider);
}

void Projectile::CreateCollider(ColliderType type, int damage, float speed)
{
    m_pProjectileCollider = new ProjectileCollider(m_Position, m_Size, type, damage);
    m_Speed = { speed , speed };
    ColliderManager::AddProjectilesCollider(m_pProjectileCollider);
}

void Projectile::Update()
{
    if (m_Direction.x != 0 || m_Direction.y != 0)
        m_Position += m_Direction * Vector2(DELTA_TIME_F  , DELTA_TIME_F )*m_Speed;

    m_Timer -= DELTA_TIME_F;
}
#endif