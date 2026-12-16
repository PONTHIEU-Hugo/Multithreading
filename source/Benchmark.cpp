#include "Benchmark.h"

#include <iomanip>
#include <iostream>
#include <utility>

namespace {
    // Affiche une durée en choisissant automatiquement l'unité la plus lisible
    void PrintDuration(std::ostream& os, double ns)
    {
        if      (ns < 1'000.0)         os << ns                   << " ns";
        else if (ns < 1'000'000.0)     os << ns / 1'000.0         << " us";
        else if (ns < 1'000'000'000.0) os << ns / 1'000'000.0     << " ms";
        else                           os << ns / 1'000'000'000.0 << " s";
    }
}

Benchmark::Benchmark(std::string name, std::chrono::milliseconds printInterval)
    : m_name(std::move(name))
    , m_printInterval(printInterval)
    , m_lastPrint(Clock::now())
{
}

void Benchmark::Start()
{
    m_running = true;
    m_start = Clock::now();   // en dernier : on ne mesure pas le code de Start()
}

void Benchmark::Stop()
{
    const Clock::time_point end = Clock::now();   // en premier : on ne mesure pas le code de Stop()

    if (!m_running)
        return;               // Stop() sans Start() : on ignore
    m_running = false;

    const std::int64_t ns =
        std::chrono::duration_cast<std::chrono::nanoseconds>(end - m_start).count();

    m_lastNs   = ns;
    m_totalNs += ns;
    ++m_count;
    if (ns < m_minNs) m_minNs = ns;
    if (ns > m_maxNs) m_maxNs = ns;

    if (end - m_lastPrint >= m_printInterval)
    {
        Print();
        ResetStats();
        m_lastPrint = Clock::now();
    }
}

void Benchmark::Print() const
{
    const double avg = static_cast<double>(m_totalNs) / static_cast<double>(m_count);

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "[" << m_name << "] " << m_count << " mesure(s)\n";
    std::cout << "  derniere : "; PrintDuration(std::cout, static_cast<double>(m_lastNs)); std::cout << '\n';
    std::cout << "  moyenne  : "; PrintDuration(std::cout, avg);                           std::cout << '\n';
    std::cout << "  min      : "; PrintDuration(std::cout, static_cast<double>(m_minNs));  std::cout << '\n';
    std::cout << "  max      : "; PrintDuration(std::cout, static_cast<double>(m_maxNs));  std::cout << '\n';
}

void Benchmark::ResetStats()
{
    m_lastNs  = 0;
    m_totalNs = 0;
    m_minNs   = std::numeric_limits<std::int64_t>::max();
    m_maxNs   = 0;
    m_count   = 0;
}