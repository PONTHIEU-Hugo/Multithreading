#ifndef PROJECTILE
#define PROJECTILE

#include "framework.h"
#include "Collider.h"

class ProjectileCollider;
struct Asset;

struct Projectile
{
    ProjectileCollider* m_pProjectileCollider = nullptr;
    Asset* m_pAsset = nullptr;

    Vector2 m_Position = {};
    Vector2 m_Size = { 50,50 };
    Vector2 m_Direction = {};
    Vector2 m_Speed ={35.f,35.f};

    float m_Timer = -1.f;

    Projectile(Vector2 pos, Vector2 size, Asset* pAsset, Vector2 Dir, float timer);
    void CreateDirection(Vector2 Dir);
    void CreateCollider(ColliderType type, int damage);
    void CreateCollider(ColliderType type, int damage, float speed);
    void Update();
    ~Projectile() = default;
};
#endif