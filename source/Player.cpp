#include "Player.h"
#include "Assets.h"

Player::Player()
{
    m_pAsset = new Asset();
    m_pAsset->m_pShapes.push_back(new Geometry::Rectangle(Vector2(100, 100), BLUE, { 0,0 }, 0));
    //m_pAsset->m_pShapes.push_back(new Geometry::Circle(25, BLUE, Vector2(0, -50), 0));
    m_pAsset->m_pShapes.push_back(new Geometry::Rectangle(Vector2(100, 25), GRAY , { 100,0 }, 0));
    m_SpeAtk.m_Cooldown = 5.f;
    m_PlayerCollider = Collider(m_Position, { 100,100 }, ColliderType::PLAYER_BOX);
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
        m_delayCD -= DELTA_TIME;

    }
}
