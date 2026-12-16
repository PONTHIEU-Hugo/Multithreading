#ifndef MOVEMENT
#define MOVEMENT

#include "framework.h"

namespace Movement
{
    struct MonoMovement
    {
        Vector2 m_Position;
        float m_Speed;
        float m_Rotation;
    };

    struct EnemyMovement
    {
        // TODO: Use AtomicVector
        Vector2 m_Positions[MAX_ENEMY];
        Vector2 m_Size[MAX_ENEMY];
        float m_Speeds[MAX_ENEMY];
        float m_Rotations[MAX_ENEMY];

        EnemyMovement();

        void Swap(size_t a, size_t b);
    };

    float LookTo(Vector2 position, Vector2 target);
    Matrix CalculateMatrix(Vector2 pos, float rot);
}

#endif