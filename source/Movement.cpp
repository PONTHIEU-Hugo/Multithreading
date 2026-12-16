#include "Movement.h"

#ifdef MOVEMENT
#include <cmath>
#include <algorithm>
#include <iostream>

Movement::EnemyMovement::EnemyMovement()
{
    std::fill(m_Positions, &m_Positions[MAX_ENEMY], Vector2(0, 0));
    std::fill(m_Size, &m_Size[MAX_ENEMY], Vector2(100, 100));
    std::fill(m_Rotations, &m_Rotations[MAX_ENEMY], 0.f);
    std::fill(m_Speeds, &m_Speeds[MAX_ENEMY], 50.f);
}

void Movement::EnemyMovement::Swap(size_t a, size_t b)
{
    if(a >= MAX_ENEMY || b >= MAX_ENEMY)
    {
        std::cout << (a >= MAX_ENEMY ? "EnemyAttack swap A was out of array" : "EnemyAttack swap B was out of array") << std::endl;
        return;
    }

    std::swap(m_Positions[a], m_Positions[b]);
    std::swap(m_Rotations[a], m_Rotations[b]);
    std::swap(m_Speeds[a], m_Speeds[b]);
}

float Movement::LookTo(Vector2 position, Vector2 target)
{
    Vector2 dir = target - position;
    return std::atan2f(dir.y, dir.x) * RAD2DEG;
}

Matrix Movement::CalculateMatrix(Vector2 pos, float rot)
{
    float rad = rot * DEG2RAD;
    float cosi = std::cos(rad);
    float sinu = std::sin(rad);
    return Matrix{
        cosi,   -sinu,  0.f,  pos.x,
        sinu,   cosi,   0.f,  pos.y,
        0.f,    0.f,    1.f,  0.f,
        0.f,    0.f,    0.f,  1.f
    };
}

#endif
