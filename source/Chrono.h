#ifndef CHRONO
#include <chrono>
#define CHRONO          (Chrono::GetInstance())
#define DELTA_TIME      (CHRONO->GetDeltaTime())
#define TOTAL_TIME      (CHRONO->GetTotalTime())

class Chrono
{
private:
    static Chrono* s_pInstance;

private:
    std::chrono::steady_clock::time_point m_StartPoint;
    std::chrono::steady_clock::time_point m_LastPoint;
    float m_DeltaTime;

private:
    Chrono();
    ~Chrono();

public:
    static Chrono* GetInstance();
    static void Release();

    void Restart();

    void Update();

    float GetDeltaTime() const { return m_DeltaTime; }
    float GetTotalTime() const { return std::chrono::duration<float>(m_LastPoint - m_StartPoint).count(); }
};
#endif