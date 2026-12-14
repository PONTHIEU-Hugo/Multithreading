#include "Player.h"
#include "Assets.h"
#include "ColliderManager.h"
Player::Player()
{
    m_pAsset = new Asset();
    m_pAsset->m_pShapes.push_back(new Geometry::Rectangle(m_Size, BLUE, { 0,0 }, 0));
    //m_pAsset->m_pShapes.push_back(new Geometry::Circle(25, BLUE, Vector2(0, -50), 0));
    m_pAsset->m_pShapes.push_back(new Geometry::Rectangle(Vector2(100, 25), GRAY , { 100,0 }, 0));
    m_SpeAtk.m_Cooldown = 5.f;

    m_pPlayerCollider =  new CharacterCollider(m_Position, m_Size, ColliderType::PLAYER_BOX);
    m_pPlayerCollider->AddHPfunction([this](int damage ){LooseHp(damage);});
    ColliderManager::AddCollider((Collider*)m_pPlayerCollider);
}
void  Player::Update()
{
    m_Atk.Update();
    m_SpeAtk.Update();
    UpdateDelayCD();
}

void Player::Attack()
{
    if (m_Atk.ready && !m_Delay)
    {
        m_Delay = true;
        m_Atk.ResetCD();
        m_pAsset->m_pShapes.push_back(new Geometry::Rectangle(Vector2(100, 100), RED,{100,0}, 0));
    }

}


void Player::SpecialAttack()
{
    if (m_SpeAtk.ready && !m_Delay)
    {
        m_Atk.ResetCD();
    }
}

void Player::UpdateDelayCD()
{
    if (m_delayCD <= 0)
    {
        m_delayCD = 0.5f;
        m_Delay = false;
//        delete m_pAsset->m_pShapes.back();
        m_pAsset->m_pShapes.pop_back();
    }
    else if (m_Delay)
    {
        m_delayCD -= DELTA_TIME_F;

    }
}

void Player::LooseHp(int damage)
{
    m_HP -= damage;
    if (m_HP <= 0)
        m_pPlayerCollider->m_IsDead = true;
}
