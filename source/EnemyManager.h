#ifndef ENEMY_MANAGER
#define ENEMY_MANAGER

#include "framework.h"
#include <cmath>
#include <cstdint>
#include "Movement.h"
#include "Attack.h"

struct Asset;
class Render;
class Scheduler;
struct Player;
class CharacterCollider;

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
    struct ChunkInfo{
        size_t attackStart = 0;
        size_t reloadStart = 0;
        size_t deadStart = 0;
    };
    struct EnnemiHP
    {
        int hp = 20;
        bool hit = false;
        void LooseHp(int damage)
        {
            hp -= damage;
            hit = true;
        }
    };
    static constexpr size_t UPDATE_CHUNK_SIZE = 1024;
    static constexpr size_t CHUNK_COUNT = (MAX_ENEMY + UPDATE_CHUNK_SIZE - 1) / UPDATE_CHUNK_SIZE;

private:
    Movement::EnemyMovement m_Movements;
    Attack::EnemyAttack m_Attacks;
    EnnemiHP m_ennemiHP[MAX_ENEMY];
    Asset* m_pEnnemyAsset = nullptr;

    Asset* m_pEnnemiesAttackAsset = nullptr;
    Asset* m_pAssets[MAX_ENEMY];
    ChunkInfo m_ChunkInfo[CHUNK_COUNT];
    ENEMY_STATUS m_Status[MAX_ENEMY];
    CharacterCollider* m_pEnnemiesColliders[MAX_ENEMY];
    
public:
    EnemyManager();
    ~EnemyManager();

    void Init();

    void Update(Scheduler* pScheduler, Player* pPlayer);
    void Draw(Render* pRender, Scheduler* pScheduler);

private:
    size_t GetTotalAlive();

    void DrawEnemyGroup(size_t beginPoint, size_t drawSize, Vector3* pTransforms);

    void UpdateEnemyGroup(size_t beginPoint, size_t updateSize, Player* pPlayer);
    void SwapEnemies(size_t a, size_t b);

    void UpdateStates(size_t beginPoint, size_t updateSize, Player* pPlayer);
    void ReorderEnnemies(size_t beginPoint, size_t updateSize);

    void UpdateMovings(size_t beginPoint, size_t updateSize, Player* pPlayer);
    void UpdateMovings_sca(size_t beginPoint, size_t updateSize, Player* pPlayer);
    void UpdateMovings_128(size_t beginPoint, size_t updateSize, Player* pPlayer);
    void UpdateMovings_256(size_t beginPoint, size_t updateSize, Player* pPlayer);
    void UpdateMovings_512(size_t beginPoint, size_t updateSize, Player* pPlayer);

    void UpdateAttackings(size_t beginPoint, size_t updateSize, Player* pPlayer);

    void UpdateReloadings(size_t beginPoint, size_t updateSize);
    void UpdateReloadings_sca(size_t beginPoint, size_t updateSize);
    void UpdateReloadings_128(size_t beginPoint, size_t updateSize);
    void UpdateReloadings_256(size_t beginPoint, size_t updateSize);
    void UpdateReloadings_512(size_t beginPoint, size_t updateSize);
};

#endif