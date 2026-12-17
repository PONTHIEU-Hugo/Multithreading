#ifndef PROJECTILEMANAGER
#define PROJECTILEMANAGER

#include "Projectile.h"
#include "framework.h"
#include <vector>
class Render;

class ProjectileManager
{
    std::vector<Projectile *> m_Projectiles;
    static ProjectileManager* s_pInstance;
public:
    ProjectileManager();
    static ProjectileManager* GetInstance();
    static void Release();
    static void AddProjectile(Projectile* pCollider);
    void Update();
    void Draw(Render* pRender);
};
#endif