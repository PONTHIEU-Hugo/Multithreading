#ifndef ATTACK
#define ATTACK

#include "framework.h"
#include "Chrono.h"
namespace Attack
{
    struct MonoAttack
    {
        int m_Damage = 1;
        float m_Cooldown = 1.f;
        float m_CurrentCooldown = 0.f;
        bool ready = true;
        void Update()
        {
            if (m_CurrentCooldown <= 0)
                ready = true;
            else if (!ready)
                m_CurrentCooldown -= DELTA_TIME_F;

        }
        void ResetCD()
        {
            m_CurrentCooldown = m_Cooldown;
            ready = false;
        }
    };

    struct EnemyAttack
    {
        // TODO: Use AtomicVector
        int m_Damage[MAX_ENEMY];
        float m_Radius[MAX_ENEMY];
        float m_Cooldown[MAX_ENEMY];
        float m_CurrentCooldown[MAX_ENEMY];

        EnemyAttack();

        void Swap(size_t a, size_t b);
    };
}

#endif