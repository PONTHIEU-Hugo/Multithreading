#ifndef ENEMY_MANAGER
#define ENEMY_MANAGER

#include "framework.h"
#include <cstdint>
#include "Movement.h"
#include "Attack.h"

struct Asset;
class Render;
class Scheduler;

class EnemyManager
{
private:
    enum class ENEMY_STATUS : uint8_t{
        MOVE,
        ATTACKING,
        RELOAD,
        DEAD,
        
        COUNT
    };

private:
    Movement::EnemyMovement m_Movements;
    Attack::EnemyAttack m_Attacks;
    Asset* m_pAssets[MAX_ENEMY];
    ENEMY_STATUS m_Status[MAX_ENEMY];
    uint16_t m_Alive = 0;
    BoundingBox m_bboxs[MAX_ENEMY];
public:
    EnemyManager();
    ~EnemyManager();

    void Update(Scheduler* pScheduler);
    void Draw(Render* pRender);

private:
    void UpdateEnemyGroup(Movement::EnemyMovement& rMovements, size_t beginPoint, size_t updateSize);
};

#endif