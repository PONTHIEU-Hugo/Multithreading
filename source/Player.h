#ifndef PLAYER
#define PLAYER

#include <atomic>
#include "framework.h"
#include "Attack.h"
#include "Collider.h"

struct Asset;
class Render;


class Player
{
public:
    Vector2 m_Position = { 0.f, 0.f };
    Vector2 m_Size = { 100.f,100.f };
    Vector2 m_Speed = {100, 100};
    float m_Rotation = 0;

    int m_HP = 50;
    std::atomic<int> m_HPLost = 0;
    CharacterCollider* m_pPlayerCollider;
    Asset* m_pHealthAsset = nullptr;

    float m_DelayCD = 0.5f;
    bool m_Delay = false;
    float m_SpecialAttackCD = 0;

    Asset* m_pAsset = nullptr;
    Asset* m_pAttackAsset = nullptr;
    Asset* m_SpeAttackAsset = nullptr;
    Attack::MonoAttack m_Atk;
    Attack::MonoAttack m_SpeAtk;

public:
    Player();
    void Init();

    void Update();
    void Draw(Render* pRender);
    void Attack();
    void SpecialAttack();
    void UpdateDelayCD();

    void LooseHp(int damage);
    void CreateSpecialAttack();

private:
    void CreateHealthAsset();
    void LooseHP();
};

#endif