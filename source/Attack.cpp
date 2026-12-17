#include "Attack.h"

#ifdef ATTACK
#include <algorithm>
#include <iostream>

Attack::EnemyAttack::EnemyAttack()
{
    std::fill(m_Damage, &m_Damage[MAX_ENEMY], 0);
    std::fill(m_Radius, &m_Radius[MAX_ENEMY], 200.f);
    std::fill(m_Cooldown, &m_Cooldown[MAX_ENEMY], 3.f);
    std::fill(m_CurrentCooldown, &m_CurrentCooldown[MAX_ENEMY], 0.f);
}

void Attack::EnemyAttack::Swap(size_t a, size_t b)
{
    if(a >= MAX_ENEMY || b >= MAX_ENEMY)
    {
        std::cout << (a >= MAX_ENEMY ? "EnemyAttack swap A was out of array" : "EnemyAttack swap B was out of array") << std::endl;
        return;
    }

    std::swap(m_Damage[a], m_Damage[b]);
    std::swap(m_Radius[a], m_Radius[b]);
    std::swap(m_Cooldown[a], m_Cooldown[b]);
    std::swap(m_CurrentCooldown[a], m_CurrentCooldown[b]);
}

#endif