#pragma once
#include <string>

#include <chrono>
#define CHRONO          (Chrono::GetInstance())
#define DELTA_TIME_D    (CHRONO->GetDeltaTime())
#define DELTA_TIME_F    (static_cast<float>(CHRONO->GetDeltaTime()))
#define TOTAL_TIME      (CHRONO->GetTotalTime())

class Chrono
{
private:
    static Chrono* s_pInstance;

private:
    std::chrono::steady_clock::time_point m_StartPoint; // Time point of the last Restart/Creation of Chrono
    std::chrono::steady_clock::time_point m_LastPoint;  // Time point of the last frame
    double m_DeltaTime;                                 // Time between previous frame and now

private:
    Chrono();
    ~Chrono();

public:
    static Chrono* GetInstance();
    static void Release();

    void Restart();

    void Update();

    double GetDeltaTime() const { return m_DeltaTime; }
    double GetTotalTime() const { return std::chrono::duration<double>(m_LastPoint - m_StartPoint).count(); }
};
