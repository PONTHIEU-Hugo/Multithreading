#include "EnemyManager.h"

#ifdef ENEMY_MANAGER
#include <iostream>
#include <cstring>
#include "Random.hpp"
#include "SIMD.h"
#include <immintrin.h>
#include "Chrono.h"
#include "Scheduler.h"
#include "Task.h"
#include "Render.h"
#include "Assets.h"
#include "Player.h"
#include "ColliderManager.h"
#include "ProjectileManager.h"
#include "Projectile.h"

EnemyManager::EnemyManager()
{
    // TODO: Create Enemies assets
    m_pEnnemyAsset = new Asset();
    m_pEnnemyAsset->AddShape(new Geometry::Rectangle({20.f, 20.f}, RED, {0, 0}, 0));
    m_pEnnemyAsset->AddShape(new Geometry::Rectangle({10.f, 20.f}, GRAY, {25, 0}, 45));
    ASSET_MANAGER->AddAsset(m_pEnnemyAsset);

    m_pEnnemiesAttackAsset = new Asset();
    m_pEnnemiesAttackAsset->AddShape(new Geometry::Rectangle({ 20.f, 20.f }, BLACK, { 0, 0 }, 0));
    ASSET_MANAGER->AddAsset(m_pEnnemiesAttackAsset);

    Init();
}

EnemyManager::~EnemyManager()
{
}

void EnemyManager::Init()
{
    std::fill(m_pAssets, &m_pAssets[MAX_ENEMY], m_pEnnemyAsset);
    std::fill(m_Status, &m_Status[MAX_ENEMY], ENEMY_STATUS::DEAD);

    m_Movements.Init();
    m_Attacks.Init();

    for (int i = 0; i < MAX_ENEMY; i++)
    {
        m_pEnnemiesColliders[i] = new CharacterCollider(m_Movements.m_Positions[i], m_Movements.m_Size[i], ColliderType::ENNEMIES_BOX);
        auto* hpTarget = &m_ennemiHP[i];
        m_pEnnemiesColliders[i]->AddHPfunction([hpTarget](int damage) {hpTarget->LooseHp(damage);});
    }
}

void EnemyManager::Update(Scheduler* pScheduler, Player* pPlayer)
{
    size_t current = 0;
    while(current + UPDATE_CHUNK_SIZE < MAX_ENEMY)
    {
        size_t updateSize = UPDATE_CHUNK_SIZE;

        if(MULTITHREADING == 1)
        {
            Task* pTask = new Task();
            pTask->SetMethod(
                [this, current, updateSize, pPlayer]()
                { this->UpdateEnemyGroup(current, updateSize, pPlayer); }
            );
            pScheduler->PushTask(pTask);
        }
        else
            UpdateEnemyGroup(current, updateSize, pPlayer);
        current += UPDATE_CHUNK_SIZE;
    }
    UpdateEnemyGroup(current, MAX_ENEMY - current, pPlayer);
    if(MULTITHREADING == 1)
        pScheduler->WaitForEnd();
}

void EnemyManager::Draw(Render *pRender, Scheduler* pScheduler)
{
    if(pRender == nullptr)
    {
        std::cout << "No render for Enemy Manager drawing" << std::endl;
        return;
    }
    Vector3* pTransforms = pRender->Allocate(m_pAssets[0], GetTotalAlive());

    size_t current = 0;
    while(current + UPDATE_CHUNK_SIZE < MAX_ENEMY)
    {
        ChunkInfo& rChunkInfo = m_ChunkInfo[current / UPDATE_CHUNK_SIZE];
        size_t drawSize = rChunkInfo.deadStart;

        if(MULTITHREADING == 1)
        {
            Task* pTask = new Task();
            pTask->SetMethod(
                [this, current, drawSize, pTransforms]()
                { this->DrawEnemyGroup(current, drawSize, pTransforms); }
            );
            pScheduler->PushTask(pTask);
        }
        else
            DrawEnemyGroup(current, drawSize, pTransforms);
        current += UPDATE_CHUNK_SIZE;
        pTransforms = &pTransforms[drawSize];
    }
    if(current != MAX_ENEMY)
    {
        ChunkInfo& rChunkInfo = m_ChunkInfo[current / UPDATE_CHUNK_SIZE];
        DrawEnemyGroup(current, rChunkInfo.deadStart, pTransforms);
    }
    if(MULTITHREADING == 1)
            pScheduler->WaitForEnd();
}

size_t EnemyManager::GetTotalAlive()
{
    size_t total = 0;
    for(size_t i = 0; i < CHUNK_COUNT; i++)
        total += m_ChunkInfo[i].deadStart;
    return total;
}

void EnemyManager::DrawEnemyGroup(size_t beginPoint, size_t drawSize, Vector3* pTransforms)
{
    for(size_t i = 0; i < drawSize; i++)
        pTransforms[i] = { m_Movements.m_Positions[beginPoint + i].x, m_Movements.m_Positions[beginPoint + i].y, m_Movements.m_Rotations[beginPoint + i] * DEG2RAD };
}

void EnemyManager::UpdateEnemyGroup(size_t beginPoint, size_t updateSize, Player *pPlayer)
{
    // Update State Machines
    ChunkInfo& rChunkInfo = m_ChunkInfo[beginPoint / UPDATE_CHUNK_SIZE];
    UpdateStates(beginPoint, updateSize, pPlayer);
    ReorderEnnemies(beginPoint, updateSize);

    if(m_Status[beginPoint] == ENEMY_STATUS::MOVE)
        UpdateMovings(beginPoint, rChunkInfo.attackStart, pPlayer);
    if (rChunkInfo.attackStart < updateSize && m_Status[beginPoint + rChunkInfo.attackStart] == ENEMY_STATUS::ATTACKING)
        UpdateAttackings(beginPoint + rChunkInfo.attackStart, rChunkInfo.reloadStart - rChunkInfo.attackStart, pPlayer);
    if(rChunkInfo.reloadStart < updateSize && m_Status[beginPoint + rChunkInfo.reloadStart] == ENEMY_STATUS::RELOAD)
        UpdateReloadings(beginPoint + rChunkInfo.reloadStart, rChunkInfo.deadStart - rChunkInfo.reloadStart);
}

void EnemyManager::SwapEnemies(size_t a, size_t b)
{
    if(a >= MAX_ENEMY || b >= MAX_ENEMY) return;

    std::swap(m_Status[a], m_Status[b]);
    std::swap(m_ennemiHP[a], m_ennemiHP[b]);
    std::swap(m_pAssets[a], m_pAssets[b]);
    std::swap(m_pEnnemiesColliders[a], m_pEnnemiesColliders[b]);
    m_Movements.Swap(a, b);
    m_Attacks.Swap(a, b);
}

void EnemyManager::UpdateStates(size_t beginPoint, size_t updateSize, Player *pPlayer)
{
    for(size_t i = beginPoint; i < beginPoint + updateSize; i++)
    {
        switch (m_Status[i])
        {
        case ENEMY_STATUS::DEAD:
        {
            if(random::GetRandomInt(0, 100) > 25)
                break;

            m_Status[i] = ENEMY_STATUS::MOVE;
            m_ennemiHP[i].hp = 20;
            m_pEnnemiesColliders[i]->m_IsDead = false;
            ColliderManager::AddCharacterCollider(m_pEnnemiesColliders[i]);

            m_Movements.m_Positions[i] = pPlayer->m_Position + 
            Vector2(
                random::GetRandomInt(0, 1) == 0 ? random::GetRandomFloat(500, 1000) : random::GetRandomFloat(-1000, -500), 
                random::GetRandomInt(0, 1) == 0 ? random::GetRandomFloat(500, 1000) : random::GetRandomFloat(-1000, -500)
            );
            m_Movements.m_Size[i] = Vector2(random::GetRandomFloat(10, 100), random::GetRandomFloat(10, 100));
            break;
        }
        case ENEMY_STATUS::MOVE:
        {
            if (Vector2Distance(m_Movements.m_Positions[i], pPlayer->m_Position) <= m_Attacks.m_Radius[i] && m_Attacks.m_CurrentCooldown[i] <= 0)
                m_Status[i] = ENEMY_STATUS::ATTACKING;
            else if (Vector2Distance(m_Movements.m_Positions[i], pPlayer->m_Position) <= m_Attacks.m_Radius[i])
                m_Status[i] = ENEMY_STATUS::RELOAD;
            if (m_ennemiHP[i].hp <= 0)
            {
                m_Status[i] = ENEMY_STATUS::DEAD;
                m_pEnnemiesColliders[i]->m_IsDead = true;
            }
            break;
        }
        case ENEMY_STATUS::ATTACKING:
        {
            if (m_ennemiHP[i].hp <= 0)
            {
                m_Status[i] = ENEMY_STATUS::DEAD;
                m_pEnnemiesColliders[i]->m_IsDead = true;
            }
            else if(Vector2Distance(m_Movements.m_Positions[i], pPlayer->m_Position) > m_Attacks.m_Radius[i])
                m_Status[i] = ENEMY_STATUS::MOVE;
            else if(m_Attacks.m_CurrentCooldown[i] > 0)
                m_Status[i] = ENEMY_STATUS::RELOAD;
            break;
        }
        case ENEMY_STATUS::RELOAD:
        {
            if (Vector2Distance(m_Movements.m_Positions[i], pPlayer->m_Position) > m_Attacks.m_Radius[i])
                m_Status[i] = ENEMY_STATUS::MOVE;
            if(m_Attacks.m_CurrentCooldown[i] <= 0)
                m_Status[i] = ENEMY_STATUS::ATTACKING;
            if (m_ennemiHP[i].hp <= 0)
            {
                m_Status[i] = ENEMY_STATUS::DEAD;
                m_pEnnemiesColliders[i]->m_IsDead = true;
            }
            break;
        }
        
        default:
            break;
        }
    }
}

void EnemyManager::ReorderEnnemies(size_t beginPoint, size_t updateSize)
{
    ChunkInfo& rChunkInfo = m_ChunkInfo[beginPoint / UPDATE_CHUNK_SIZE];
    rChunkInfo.attackStart = 0;    
    rChunkInfo.reloadStart = 0;    
    rChunkInfo.deadStart = 0;    
    
    for(size_t i = beginPoint; i < beginPoint + updateSize; i++)
    {
        switch (m_Status[i])
        {
        case ENEMY_STATUS::DEAD:
            break;
        case ENEMY_STATUS::MOVE:
            SwapEnemies(i,                                      beginPoint + rChunkInfo.deadStart);
            SwapEnemies(beginPoint + rChunkInfo.deadStart,      beginPoint + rChunkInfo.reloadStart);
            SwapEnemies(beginPoint + rChunkInfo.reloadStart,    beginPoint + rChunkInfo.attackStart);
            rChunkInfo.attackStart++;
            rChunkInfo.reloadStart++;
            rChunkInfo.deadStart++;
            break;
        case ENEMY_STATUS::ATTACKING:
            SwapEnemies(i,                                      beginPoint + rChunkInfo.deadStart);
            SwapEnemies(beginPoint + rChunkInfo.deadStart,      beginPoint + rChunkInfo.reloadStart);
            rChunkInfo.reloadStart++;
            rChunkInfo.deadStart++;
            break;
        case ENEMY_STATUS::RELOAD:
            SwapEnemies(i,                                      beginPoint + rChunkInfo.deadStart);
            rChunkInfo.deadStart++;
            break;
        
        default:
            break;
        }
    }
}

// Moving

void EnemyManager::UpdateMovings(size_t beginPoint, size_t updateSize, Player *pPlayer)
{
    // SIMD General
    SIMD_Level level = SIMD_Interface::GetBest();
    switch (level)
    {
    case SIMD_Level::MM128:
        UpdateMovings_128(beginPoint, updateSize, pPlayer);
        break;
    case SIMD_Level::MM256:
        UpdateMovings_256(beginPoint, updateSize, pPlayer);
        break;
    case SIMD_Level::MM512:
        UpdateMovings_512(beginPoint, updateSize, pPlayer);
        break;
    
    default:
        UpdateMovings_sca(beginPoint, updateSize, pPlayer);
        break;
    }
}

void EnemyManager::UpdateMovings_sca(size_t beginPoint, size_t updateSize, Player *pPlayer)
{
    float dt = DELTA_TIME_F;
    for(size_t i = beginPoint; i < beginPoint + updateSize; i++)
        m_Movements.m_Positions[i] += Vector2Normalize(pPlayer->m_Position - m_Movements.m_Positions[i]) * (m_Movements.m_Speeds[i] * dt);
}
void EnemyManager::UpdateMovings_128(size_t beginPoint, size_t updateSize, Player *pPlayer)
{
    SIMD_Level level = SIMD_Interface::GetBest();
    size_t step = SIMD_Interface::GetStepSize<Vector2>(level); // 128 / 64 = 2
    float dt = DELTA_TIME_F;

    size_t simdEnd = updateSize - (updateSize % (step * 2));

    for(size_t i = beginPoint; i < beginPoint + simdEnd; i += step * 2)
    {
        __m128 speedLo = _mm_mul_ps(_mm_loadu_ps(&m_Movements.m_Speeds[i]), _mm_set1_ps(dt));
        __m128 speedHi = _mm_unpackhi_ps(speedLo, speedLo);
        speedLo = _mm_unpacklo_ps(speedLo, speedLo);

        __m128 positions = _mm_loadu_ps(&m_Movements.m_Positions[i].x);
        Vector2 v2Directions[2] = {};
        for(size_t j = 0; j < step; j++)
            v2Directions[j] = Vector2Normalize(pPlayer->m_Position - m_Movements.m_Positions[i + j]);
        __m128 directions = _mm_loadu_ps(&v2Directions->x);

        speedLo = _mm_mul_ps(speedLo, directions);
        speedLo = _mm_add_ps(positions, speedLo);
        _mm_storeu_ps(&m_Movements.m_Positions[i].x, speedLo);

        positions = _mm_loadu_ps(&m_Movements.m_Positions[i + step].x);
        for(size_t j = 0; j < step; j++)
            v2Directions[j] = Vector2Normalize(pPlayer->m_Position - m_Movements.m_Positions[i + j + step]);
        directions = _mm_loadu_ps(&v2Directions->x);

        speedHi = _mm_mul_ps(speedHi, directions);
        speedHi = _mm_add_ps(positions, speedHi);
        _mm_storeu_ps(&m_Movements.m_Positions[i + step].x, speedHi);
    }
    for(size_t i = beginPoint + simdEnd; i < beginPoint + updateSize; i++)
        m_Movements.m_Positions[i] += Vector2Normalize(pPlayer->m_Position - m_Movements.m_Positions[i]) * (m_Movements.m_Speeds[i] * dt);
}
SIMD_TARGET_AVX2
void EnemyManager::UpdateMovings_256(size_t beginPoint, size_t updateSize, Player *pPlayer)
{
    SIMD_Level level = SIMD_Interface::GetBest();
    size_t step = SIMD_Interface::GetStepSize<Vector2>(level); // 128 / 64 = 2
    float dt = DELTA_TIME_F;

    size_t simdEnd = updateSize - (updateSize % (step * 2));

    for(size_t i = beginPoint; i < beginPoint + simdEnd; i += step * 2)
    {
        __m256 speedLo = _mm256_mul_ps(_mm256_loadu_ps(&m_Movements.m_Speeds[i]), _mm256_set1_ps(dt));          // v0, v1, v2, v3, v4, v5, v6, v7
        __m256 speedHi = _mm256_unpackhi_ps(speedLo, speedLo);
        speedLo = _mm256_unpacklo_ps(speedLo, speedLo);
        {
            __m256 lo = _mm256_permute2f128_ps(speedLo, speedHi, 0x20);
            __m256 hi = _mm256_permute2f128_ps(speedLo, speedHi, 0x31);
            speedLo = lo;
            speedHi = hi;
        }

        __m256 positions = _mm256_loadu_ps(&m_Movements.m_Positions[i].x);
        Vector2 v2Directions[4] = {};
        for(size_t j = 0; j < step; j++)
            v2Directions[j] = Vector2Normalize(pPlayer->m_Position - m_Movements.m_Positions[i + j]);
        __m256 directions = _mm256_loadu_ps(&v2Directions->x);

        speedLo = _mm256_mul_ps(speedLo, directions);
        speedLo = _mm256_add_ps(positions, speedLo);
        _mm256_storeu_ps(&m_Movements.m_Positions[i].x, speedLo);

        positions = _mm256_loadu_ps(&m_Movements.m_Positions[i + step].x);
        for(size_t j = 0; j < step; j++)
            v2Directions[j] = Vector2Normalize(pPlayer->m_Position - m_Movements.m_Positions[i + j + step]);
        directions = _mm256_loadu_ps(&v2Directions->x);

        speedHi = _mm256_mul_ps(speedHi, directions);
        speedHi = _mm256_add_ps(positions, speedHi);
        _mm256_storeu_ps(&m_Movements.m_Positions[i + step].x, speedHi);
    }
    for(size_t i = beginPoint + simdEnd; i < beginPoint + updateSize; i++)
        m_Movements.m_Positions[i] += Vector2Normalize(pPlayer->m_Position - m_Movements.m_Positions[i]) * (m_Movements.m_Speeds[i] * dt);
}
SIMD_TARGET_AVX512
void EnemyManager::UpdateMovings_512(size_t beginPoint, size_t updateSize, Player *pPlayer)
{
    SIMD_Level level = SIMD_Interface::GetBest();
    size_t step = SIMD_Interface::GetStepSize<Vector2>(level); // 128 / 64 = 2
    float dt = DELTA_TIME_F;

    size_t simdEnd = updateSize - (updateSize % step);

    const __m512i iSpeed16 = _mm512_set_epi32(7,7, 6,6, 5,5, 4,4, 3,3, 2,2, 1,1, 0,0);  // Remplit les cases dans le sens inverse 15 -> 0
    for(size_t i = beginPoint; i < beginPoint + simdEnd; i += step)
    {
        __m256 speed8 = _mm256_mul_ps(_mm256_loadu_ps(&m_Movements.m_Speeds[i]), _mm256_set1_ps(dt));
        __m512 speed16 = _mm512_castps256_ps512(speed8);
        speed16 = _mm512_permutexvar_ps(iSpeed16, speed16);
                
        __m512 positions = _mm512_loadu_ps(&m_Movements.m_Positions[i].x);
        Vector2 v2Directions[8];
        for(size_t j = 0; j < step; j++)
            v2Directions[j] = Vector2Normalize(pPlayer->m_Position - m_Movements.m_Positions[i + j]);
        __m512 directions = _mm512_loadu_ps(&v2Directions->x);

        speed16 = _mm512_mul_ps(speed16, directions);
        speed16 = _mm512_add_ps(positions, speed16);
        _mm512_storeu_ps(&m_Movements.m_Positions[i].x, speed16);
    }
    for(size_t i = beginPoint + simdEnd; i < beginPoint + updateSize; i++)
        m_Movements.m_Positions[i] += Vector2Normalize(pPlayer->m_Position - m_Movements.m_Positions[i]) * (m_Movements.m_Speeds[i] * dt);
}

// Attacking

void EnemyManager::UpdateAttackings(size_t beginPoint, size_t updateSize, Player *pPlayer)
{
    for(size_t i = beginPoint; i < beginPoint + updateSize; i++)
    {
        Projectile* pProjectile = new Projectile(m_Movements.m_Positions[i], Vector2(50, 50), m_pEnnemiesAttackAsset, Vector2(0, 0), 5.f);
        pProjectile->CreateCollider(ColliderType::ENNEMIES_ATTACK_BOX, 10);
        pProjectile->CreateDirection(pPlayer->m_Position);
        ProjectileManager::AddProjectile(pProjectile);
        m_Attacks.m_CurrentCooldown[i] = m_Attacks.m_Cooldown[i];
    }
}

// Reloading

void EnemyManager::UpdateReloadings(size_t beginPoint, size_t updateSize)
{
    // SIMD General
    SIMD_Level level = SIMD_Interface::GetBest();
    switch (level)
    {
    case SIMD_Level::MM128:
        UpdateReloadings_128(beginPoint, updateSize);
        break;
    case SIMD_Level::MM256:
        UpdateReloadings_256(beginPoint, updateSize);
        break;
    case SIMD_Level::MM512:
        UpdateReloadings_512(beginPoint, updateSize);
        break;
    
    default:
        UpdateReloadings_sca(beginPoint, updateSize);
        break;
    }
}

void EnemyManager::UpdateReloadings_sca(size_t beginPoint, size_t updateSize)
{
    float dt = DELTA_TIME_F;
    for(size_t i = beginPoint; i < beginPoint + updateSize; i++)
        m_Attacks.m_CurrentCooldown[i] -= dt;
}
void EnemyManager::UpdateReloadings_128(size_t beginPoint, size_t updateSize)
{
    SIMD_Level level = SIMD_Interface::GetBest();
    size_t step = SIMD_Interface::GetStepSize<float>(level);

    float dt = DELTA_TIME_F;
    size_t simdEnd = updateSize - (updateSize % step);

    for(size_t i = beginPoint; i < beginPoint + simdEnd; i += step)
        _mm_storeu_ps(&m_Attacks.m_CurrentCooldown[i], _mm_sub_ps(_mm_loadu_ps(&m_Attacks.m_CurrentCooldown[i]), _mm_set1_ps(dt)));
    
    for(size_t i = beginPoint + simdEnd; i < beginPoint + updateSize; i++)
        m_Attacks.m_CurrentCooldown[i] -= dt;
}
SIMD_TARGET_AVX2
void EnemyManager::UpdateReloadings_256(size_t beginPoint, size_t updateSize)
{
    SIMD_Level level = SIMD_Interface::GetBest();
    size_t step = SIMD_Interface::GetStepSize<float>(level);

    float dt = DELTA_TIME_F;
    size_t simdEnd = updateSize - (updateSize % step);

    for(size_t i = beginPoint; i < beginPoint + simdEnd; i += step)
        _mm256_storeu_ps(&m_Attacks.m_CurrentCooldown[i], _mm256_sub_ps(_mm256_loadu_ps(&m_Attacks.m_CurrentCooldown[i]), _mm256_set1_ps(dt)));
    
    for(size_t i = beginPoint + simdEnd; i < beginPoint + updateSize; i++)
        m_Attacks.m_CurrentCooldown[i] -= dt;
}
SIMD_TARGET_AVX512
void EnemyManager::UpdateReloadings_512(size_t beginPoint, size_t updateSize)
{
    SIMD_Level level = SIMD_Interface::GetBest();
    size_t step = SIMD_Interface::GetStepSize<float>(level);

    float dt = DELTA_TIME_F;
    size_t simdEnd = updateSize - (updateSize % step);

    for(size_t i = beginPoint; i < beginPoint + simdEnd; i += step)
        _mm512_storeu_ps(&m_Attacks.m_CurrentCooldown[i], _mm512_sub_ps(_mm512_loadu_ps(&m_Attacks.m_CurrentCooldown[i]), _mm512_set1_ps(dt)));
    
    for(size_t i = beginPoint + simdEnd; i < beginPoint + updateSize; i++)
        m_Attacks.m_CurrentCooldown[i] -= dt;
}

#endif