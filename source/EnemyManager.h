#ifndef ENEMY_MANAGER
#define ENEMY_MANAGER

#include "framework.h"
#include <cstdint>
#include <vector> // TODO: Remove std::vector

struct Asset;
class Render;

constexpr size_t MAX_ENEMY = 1000;

class EnemyManager
{
private:
    enum class ENEMY_STATUS : uint8_t{
        MOVE,
        ATTACK,
        RELOAD,
        DEAD,
        
        COUNT
    };

private:
    Vector2 m_Positions[MAX_ENEMY];
    float m_Rotations[MAX_ENEMY];
    Asset* m_pAssets[MAX_ENEMY];
    ENEMY_STATUS m_Status[MAX_ENEMY];
    uint16_t m_Alive = 0;

public:
    EnemyManager();
    ~EnemyManager();

    void Update();
    void Draw(Render* pRender);
};

#endif