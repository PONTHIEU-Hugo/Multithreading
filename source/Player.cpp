#include "Player.h"
#include "Assets.h"

Player::Player()
{
    m_pAsset = new Asset();
    m_pAsset->m_pShapes.push_back(new Geometry::Rectangle(Vector2(100, 100), BLUE, m_Position, 0));
    m_pAsset->m_pShapes.push_back(new Geometry::Circle(25, BLUE, Vector2(0, -50), 0));
    m_SpeAtk.m_Cooldown = 5.f;
}
void  Player::Update()
{
    if (m_Delay)
        m_delayCD -= DELTA_TIME;

    m_Atk.Update();
    m_SpeAtk.Update();
}

void Player::Attack()
{
    if (m_Atk.ready && !m_Delay)
    {
        m_Atk.ResetCD();
        m_pAsset->m_pShapes.push_back(new Geometry::Rectangle(Vector2(200, 100), BLUE, Vector2{ m_Position.x,m_Position.y + 100 }, 0));
    }

}


void Player::SpecialAttack()
{
    if (m_SpeAtk.ready && !m_Delay)
    {
        m_Atk.ResetCD();
    }
}