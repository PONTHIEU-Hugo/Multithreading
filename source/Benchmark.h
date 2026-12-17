#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>
#include <vector>

class Benchmark {
public:
    using Clock = std::chrono::steady_clock;

    explicit Benchmark(std::string name = "Benchmark",
                       std::chrono::milliseconds printInterval = std::chrono::seconds(1));

    // Début de la section à mesurer (ouvre aussi le premier tronçon)
    void Start();

    // Ferme le tronçon en cours sous le nom 'label' et ouvre le suivant.
    // Les Mark doivent être appelés dans le même ordre à chaque passage.
    void Mark(const std::string& label);

    // Fin de la section : enregistre la durée totale, affiche si l'intervalle est écoulé
    void Stop();

    // Vrai entre Start() et Stop()
    bool IsStarted() const { return m_running; }

private:
    struct Stats {
        std::int64_t  lastNs  = 0;
        std::int64_t  totalNs = 0;
        std::int64_t  minNs   = std::numeric_limits<std::int64_t>::max();
        std::int64_t  maxNs   = 0;
        std::uint64_t count   = 0;

        void   Add(std::int64_t ns);
        void   Reset();
        double AvgNs() const;
    };

    struct Section {
        std::string name;
        Stats       stats;
    };

    void Print() const;
    void ResetStats();

    std::string        m_name;
    Clock::duration    m_printInterval;
    Clock::time_point  m_start{};
    Clock::time_point  m_lastMark{};
    Clock::time_point  m_lastPrint;
    bool               m_running = false;

    // Tronçons, dans l'ordre d'exécution (un vector garde cet ordre, une map trierait par nom)
    std::vector<Section> m_sections;
    std::size_t          m_markIndex = 0;

    // Statistiques de la section complète Start() -> Stop()
    Stats m_total;
};

#endif // BENCHMARK_H