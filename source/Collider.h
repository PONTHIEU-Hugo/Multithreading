#ifndef COLLIDER
#define COLLIDER
#include "framework.h"
#include <functional>
#include "Chrono.h"
enum ColliderType
{
	PLAYER_BOX,
	ENNEMIES_BOX,
	PLAYER_ATTACK_BOX,
	ENNEMIES_ATTACK_BOX,
	NONE

};

class Collider
{
	public:
	BoundingBox m_bbox;
	Vector2& m_size;
	Vector2& m_pos;
	ColliderType type = NONE;
	bool IsAPojectile = false;
public:
	Collider(Vector2& pos, Vector2& size, ColliderType t) : m_pos(pos), m_size(size)
	{

		m_bbox.min = { m_pos.x - m_size.x / 2, m_pos.y - m_size.x / 2, 0 };
		m_bbox.max = { m_pos.x + m_size.x / 2, m_pos.y + m_size.x / 2, 0 };
		type = t;
		if (t == PLAYER_ATTACK_BOX || t == ENNEMIES_ATTACK_BOX)
			IsAPojectile = true;
	}
	virtual void Update()
	{
		m_bbox.min = { m_pos.x - m_size.x / 2, m_pos.y - m_size.x / 2, 0 };
		m_bbox.max = { m_pos.x + m_size.x / 2, m_pos.y + m_size.x / 2, 0 };
	}
	
	

};

class CharacterCollider : public Collider
{
public:
	std::function<void(int)> m_HPfunction;
	bool m_IsDead = false;

	CharacterCollider(Vector2& pos, Vector2& size, ColliderType t) : Collider(pos, size, t) {};
	void AddHPfunction(std::function<void(int)> HPFunction)
	{
		m_HPfunction = HPFunction;
	}
};

class ProjectileCollider : public Collider
{
	bool m_TimerFinish = false;
public:
	float m_Damage = -1.f;

	ProjectileCollider(Vector2& pos, Vector2& size, ColliderType t, float damage) : 
		Collider(pos, size, t) 
	{
		m_Damage = damage;
	}
	void Update() override
	{
		Collider::Update();
		UpdateProjectile();
	}
	bool CheckProjectile() { return m_TimerFinish; }
};

#endif
