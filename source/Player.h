#ifndef PLAYER
#define PLAYER

#include "framework.h"
#include "Attack.h"
#include "Collider.h"

struct Asset;


class Player
{
public:
    Vector2 m_Position = { 0.f, 0.f };
    Vector2 m_Size = { 100.f,100.f };
    Vector2 m_Speed = {100, 100};

    int m_HP = 50;

    CharacterCollider* m_pPlayerCollider;

    float m_Rotation = 0;
    float m_DelayCD = 0.5f;
    float m_SpecialAttackCD = 0;

    bool m_Delay = false;

    Asset* m_pAsset = nullptr;
    Asset* m_pAttackAsset = nullptr;
    Asset* m_SpeAttackAsset = nullptr;
    Attack::MonoAttack m_Atk;
    Attack::MonoAttack m_SpeAtk;

    Player();
    void Update();
    void Attack();
    void SpecialAttack();
    void UpdateDelayCD();

    void LooseHp(int damage);
    void CreateSpecialAttack();
};

#endif