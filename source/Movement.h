#ifndef MOVEMENT
#define MOVEMENT

#include "framework.h"

namespace Movement
{
    struct MonoMovement
    {
        Vector2 m_Position;
        Vector2 m_Direction;
        float m_Speed;
        float m_Rotation;
    };

    struct EnemyMovement
    {
        // TODO: Use AtomicVector
        Vector2 m_Positions[MAX_ENEMY];
        Vector2 m_Directions[MAX_ENEMY];
        float m_Speeds[MAX_ENEMY];
        float m_Rotations[MAX_ENEMY];
    };
}

#endif