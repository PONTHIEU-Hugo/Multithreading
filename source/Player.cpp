#include "Player.h"
#include "Assets.h"
#include "ColliderManager.h"
#include "Projectile.h"
#include "ProjectileManager.h"
#include <cmath>

Player::Player()
{
    m_pAsset = new Asset();
    m_pAsset->AddShape(new Geometry::Rectangle(m_Size, BLUE, { 0,0 }, 0));
    //m_pAsset->m_pShapes.push_back(new Geometry::Circle(25, BLUE, Vector2(0, -50), 0));
    m_pAsset->AddShape(new Geometry::Rectangle(Vector2(100, 25), GRAY , { 100,0 }, 0));
    
    ASSET_MANAGER->AddAsset(m_pAsset);
    m_SpeAtk.m_Cooldown = 10.f;

    m_pPlayerCollider =  new CharacterCollider(m_Position, m_Size, ColliderType::PLAYER_BOX);
    m_pPlayerCollider->AddHPfunction([this](int damage ){LooseHp(damage);});
    ColliderManager::AddCharacterCollider(m_pPlayerCollider);


    m_pAttackAsset = new Asset();
    m_pAttackAsset->AddShape(new Geometry::Rectangle(m_Size, RED, Vector2(0, 0), 0));
    ASSET_MANAGER->AddAsset(m_pAttackAsset);

    m_SpeAttackAsset = new Asset();
    m_SpeAttackAsset->AddShape(new Geometry::Rectangle(m_Size / 2, DARKBLUE, Vector2(0, 0), 0));
    ASSET_MANAGER->AddAsset(m_SpeAttackAsset);

}
void  Player::Update()
{
    m_Atk.Update();
    m_SpeAtk.Update();
    UpdateDelayCD();

    if (m_SpecialAttackCD > 0)
    {
        CreateSpecialAttack();
        m_SpecialAttackCD -= DELTA_TIME_F;
    }
}

void Player::Attack()
{
    if (m_Atk.ready && !m_Delay)
    {
        m_Delay = true;
        m_Atk.ResetCD();

        float angle = m_Rotation * (3.14f / 180.f);

        Vector2 projectilePose = m_Position  ;
        projectilePose.x += 100 * std::cos(angle);
        projectilePose.y += 100 * std::sin(angle);

        Projectile* pProjectile = new Projectile(projectilePose,m_Size,m_pAttackAsset, Vector2(0, 0), 3.5f);
        pProjectile->CreateCollider(ColliderType::PLAYER_ATTACK_BOX, 10);
        ProjectileManager::AddProjectile(pProjectile);
       
    }
}

void Player::SpecialAttack()
{
    if (m_SpeAtk.ready && !m_Delay)
    {
        m_Delay = true;
        m_SpeAtk.ResetCD();

        m_SpecialAttackCD = 3.f;

        CreateSpecialAttack();

    }
}

void Player::UpdateDelayCD()
{
    if (m_DelayCD <= 0)
    {
        m_DelayCD = 0.5f;
        m_Delay = false;
    }
    else if (m_Delay)
    {
        m_DelayCD -= DELTA_TIME_F;

    }
}

void Player::LooseHp(int damage)
{
    m_HP -= damage;
    if (m_HP <= 0)
        m_pPlayerCollider->m_IsDead = true;
}

void Player::CreateSpecialAttack()
{

    float angle = m_Rotation * (3.14f / 180.f);

    Vector2 projectilePose = m_Position;
    projectilePose.x += 100 * std::cos(angle);
    projectilePose.y += 100 * std::sin(angle);

    Projectile* pProjectile = new Projectile(m_Position, m_Size / 2, m_SpeAttackAsset, Vector2(0, 0), 5.f);
    pProjectile->CreateCollider(ColliderType::PLAYER_ATTACK_BOX, 30, 800);
    pProjectile->CreateDirection(projectilePose);
    ProjectileManager::AddProjectile(pProjectile);
}
