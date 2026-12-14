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
	BoundingBox bbox;
	Vector2 size{};
	ColliderType type = NONE;
	bool IsAPojectile = false;
public:
	Collider() {};
	virtual void Update(Vector2 pos)
	{
		bbox.min = { pos.x + size.x / 2, pos.y + size.x / 2, 0 };
		bbox.max = { pos.x + size.x / 2, pos.y + size.x / 2, 0 };
	}
	Collider(Vector2 pos, Vector2 size, ColliderType t)
	{
		bbox.min = { pos.x + size.x / 2, pos.y + size.x / 2, 0 };
		bbox.max = { pos.x + size.x / 2, pos.y + size.x / 2, 0 };
		type = t;
		if (t == PLAYER_ATTACK_BOX || t == ENNEMIES_ATTACK_BOX)
			IsAPojectile = true;
	}
	

};

class CharacterCollider : public Collider
{
public:
	std::function<void(int)> m_HPfunction;
	bool m_IsDead = false;

	CharacterCollider(Vector2 pos, Vector2 size, ColliderType t) : Collider(pos, size, t) {};
	void AddHPfunction(std::function<void(int)> HPFunction)
	{
		m_HPfunction = HPFunction;
	}
};

class ProjectileCollider : public Collider
{
	std::function<void(int)> m_HPfunction;
	float m_Timer = -1.f;
	Vector2 m_direction = { 0,0 };
	
public:
	float m_Damage = -1.f;
	ProjectileCollider(Vector2 pos, Vector2 size, ColliderType t, float timer):Collider(pos, size, t)
	{
		m_Timer = timer;
	}
	ProjectileCollider(Vector2 pos, Vector2 size, Vector2 dir, ColliderType t, float timer, float damage) : 
		Collider(pos, size, t) 
	{
		m_Timer = timer; m_Damage = damage; m_direction = dir;
	}
	void Update(Vector2 pos) override
	{
		Collider::Update(pos);
		UpdateProjectile();
	}
	bool CheckProjectile(){return (m_Timer <= 0);}
	void UpdateProjectile() { m_Timer -= DELTA_TIME_F; }
};

#endif
