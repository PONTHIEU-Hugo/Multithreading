#include "Chrono.h"
#include <sstream>
#include <iomanip>
#include <iostream>

Chrono* Chrono::s_pInstance = nullptr;

Chrono::Chrono() 
{ 
	Restart();
}

Chrono* Chrono::GetInstance()
{
	if (s_pInstance == nullptr) s_pInstance = new Chrono();
	return s_pInstance;
}

void Chrono::Release()
{
	if (s_pInstance != nullptr)
	{
		delete s_pInstance;
		s_pInstance = nullptr;
	}
}

Chrono::~Chrono()
{
	s_pInstance = nullptr;
}

void Chrono::Restart()
{
	m_StartPoint = std::chrono::steady_clock::now();
	m_LastPoint = m_StartPoint;
	m_DeltaTime = 0.f;
}

void Chrono::Update()
{
	auto now = std::chrono::steady_clock::now();
	m_DeltaTime = std::chrono::duration<double>(now - m_LastPoint).count();
	m_LastPoint = now;
}