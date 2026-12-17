#include "Player.h"

#ifdef PLAYER
#include "Assets.h"
#include "ColliderManager.h"
#include "Projectile.h"
#include "ProjectileManager.h"
#include "Render.h"
#include <cmath>

Player::Player()
{
    m_pAsset = new Asset();
    m_pAsset->AddShape(new Geometry::Rectangle(m_Size, BLUE, { 0,0 }, 0));
    m_pAsset->AddShape(new Geometry::Rectangle(Vector2(100, 25), GRAY , { 100,0 }, 0));
    ASSET_MANAGER->AddAsset(m_pAsset);

    m_pHealthAsset = new Asset();
    m_pHealthAsset->AddShape(new Geometry::Triangle(Vector2(0, -50), Vector2(-43.30, 25), Vector2(0, 0), BLACK, Vector2(0, 0), 0));
    m_pHealthAsset->AddShape(new Geometry::Triangle(Vector2(43.30, 25), Vector2(-43.30, 25), Vector2(0, 0), BLACK, Vector2(0, 0), 0));
    m_pHealthAsset->AddShape(new Geometry::Triangle(Vector2(43.30, 25), Vector2(0, -50), Vector2(0, 0), BLACK, Vector2(0, 0), 0));
    m_pHealthAsset->AddShape(new Geometry::Triangle(Vector2(0, 50), Vector2(-43.30, -25), Vector2(0, 0), BLACK, Vector2(0, 0), 0));
    m_pHealthAsset->AddShape(new Geometry::Triangle(Vector2(43.30, -25), Vector2(-43.30, -25), Vector2(0, 0), BLACK, Vector2(0, 0), 0));
    m_pHealthAsset->AddShape(new Geometry::Triangle(Vector2(43.30, -25), Vector2(0, 50), Vector2(0, 0), BLACK, Vector2(0, 0), 0));

    m_SpeAtk.m_Cooldown = 10.f;

    m_pAttackAsset = new Asset();
    m_pAttackAsset->AddShape(new Geometry::Rectangle(m_Size, RED, Vector2(0, 0), 0));
    ASSET_MANAGER->AddAsset(m_pAttackAsset);

    m_SpeAttackAsset = new Asset();
    m_SpeAttackAsset->AddShape(new Geometry::Rectangle(m_Size / 2, DARKBLUE, Vector2(0, 0), 0));
    ASSET_MANAGER->AddAsset(m_SpeAttackAsset);

    m_pPlayerCollider =  new CharacterCollider(m_Position, m_Size, ColliderType::PLAYER_BOX);
    m_pPlayerCollider->AddHPfunction([this](int damage ){LooseHp(damage);});
}
void Player::Init()
{
    m_Position = { 0.f, 0.f };
    m_Size = { 100.f,100.f };
    m_Speed = {100, 100};
    m_Rotation = 0;
    m_HP = 50;
    m_HPLost.store(0);
    m_DelayCD = 0.5f;
    m_Delay = false;
    m_SpecialAttackCD = 0;
    m_pPlayerCollider->m_IsDead = false;
    ColliderManager::AddCharacterCollider(m_pPlayerCollider);

    // HEALTH
    CreateHealthAsset();
}
void Player::Update()
{
    m_Atk.Update();
    m_SpeAtk.Update();
    UpdateDelayCD();
    LooseHP();

    if (m_SpecialAttackCD > 0)
    {
        CreateSpecialAttack();
        m_SpecialAttackCD -= DELTA_TIME_F;
    }
}

void Player::Draw(Render *pRender)
{
    pRender->Draw(m_Position, m_Rotation, m_pAsset);

    Vector2 healtPos = m_Position - Vector2(590, 300);
    float healthRot = 0.f;
    pRender->Draw(healtPos, healthRot, m_pHealthAsset);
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
    if(m_HP - m_HPLost.load() > 0)
        m_HPLost.fetch_add(damage);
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

void Player::CreateHealthAsset()
{
    float red[4] = { static_cast<float>(RED.r), static_cast<float>(RED.g), static_cast<float>(RED.b), static_cast<float>(RED.a) };
    float orange[4] = { static_cast<float>(ORANGE.r), static_cast<float>(ORANGE.g), static_cast<float>(ORANGE.b), static_cast<float>(ORANGE.a) };
    float green[4] = { static_cast<float>(LIME.r), static_cast<float>(LIME.g), static_cast<float>(LIME.b), static_cast<float>(LIME.a) };
    float halfHP = m_HP * 0.5f;
    for(int i = 0; i < m_HP; i += 3)
    {
        float t = static_cast<float>(i) / static_cast<float>(m_HP);
        float u = t <= 0.5f ? i / halfHP : (i - halfHP) / halfHP;
        Color col = WHITE;
        if(t <= 0.5f)
            col = { 
                static_cast<unsigned char>(red[0] + (orange[0] - red[0]) * u),
                static_cast<unsigned char>(red[1] + (orange[1] - red[1]) * u),
                static_cast<unsigned char>(red[2] + (orange[2] - red[2]) * u),
                static_cast<unsigned char>(red[3] + (orange[3] - red[3]) * u)
            };
        else
            col = { 
                static_cast<unsigned char>(orange[0] + (green[0] - orange[0]) * u),
                static_cast<unsigned char>(orange[1] + (green[1] - orange[1]) * u),
                static_cast<unsigned char>(orange[2] + (green[2] - orange[2]) * u),
                static_cast<unsigned char>(orange[3] + (green[3] - orange[3]) * u)
            };

        if(i % 2 == 0)
        {
            m_pHealthAsset->AddShape(new Geometry::Triangle(Vector2(0, -50), Vector2(-43.30, 25), Vector2(0, 0), col, Vector2(0, 0), 0));
            if(i + 1 < m_HP)
                m_pHealthAsset->AddShape(new Geometry::Triangle(Vector2(43.30, 25), Vector2(-43.30, 25), Vector2(0, 0), col, Vector2(0, 0), 0));
            if(i + 2 < m_HP)
                m_pHealthAsset->AddShape(new Geometry::Triangle(Vector2(43.30, 25), Vector2(0, -50), Vector2(0, 0), col, Vector2(0, 0), 0));
        }
        else
        {
            m_pHealthAsset->AddShape(new Geometry::Triangle(Vector2(0, 50), Vector2(-43.30, -25), Vector2(0, 0), col, Vector2(0, 0), 0));
            if(i + 1 < m_HP)
                m_pHealthAsset->AddShape(new Geometry::Triangle(Vector2(43.30, -25), Vector2(-43.30, -25), Vector2(0, 0), col, Vector2(0, 0), 0));
            if(i + 2 < m_HP)
                m_pHealthAsset->AddShape(new Geometry::Triangle(Vector2(43.30, -25), Vector2(0, 50), Vector2(0, 0), col, Vector2(0, 0), 0));
        }
    }
    ASSET_MANAGER->AddAsset(m_pHealthAsset);
}
void Player::LooseHP()
{
    int lost = m_HPLost.load();
    m_HP -= lost;
    m_HPLost.store(0);
    for(int i = 0; i < lost; i++)
        m_pHealthAsset->PopLast();
}

#endif