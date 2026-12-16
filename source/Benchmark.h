#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <chrono>
#include <cstdint>
#include <limits>
#include <string>

class Benchmark {
public:
    using Clock = std::chrono::steady_clock;

    explicit Benchmark(std::string name = "Benchmark",
                       std::chrono::milliseconds printInterval = std::chrono::seconds(1));

    // Début de la section à mesurer
    void Start();

    // Fin de la section : enregistre la durée, affiche si l'intervalle est écoulé
    void Stop();

private:
    void Print() const;
    void ResetStats();

    std::string        m_name;
    Clock::duration    m_printInterval;
    Clock::time_point  m_start{};
    Clock::time_point  m_lastPrint;
    bool               m_running = false;

    // Statistiques de la fenêtre courante (depuis le dernier affichage)
    std::int64_t  m_lastNs  = 0;
    std::int64_t  m_totalNs = 0;
    std::int64_t  m_minNs   = std::numeric_limits<std::int64_t>::max();
    std::int64_t  m_maxNs   = 0;
    std::uint64_t m_count   = 0;
};

#endif // BENCHMARK_H