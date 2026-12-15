#include "Benchmark.h"

#include <algorithm>
#include <cassert>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <utility>

namespace {
    // Formate une durée en choisissant automatiquement l'unité la plus lisible.
    // On passe par un ostringstream pour ne pas modifier l'état de std::cout.
    std::string FormatDuration(double ns)
    {
        std::ostringstream os;
        os << std::fixed << std::setprecision(3);
        if      (ns < 1'000.0)         os << ns                   << " ns";
        else if (ns < 1'000'000.0)     os << ns / 1'000.0         << " us";
        else if (ns < 1'000'000'000.0) os << ns / 1'000'000.0     << " ms";
        else                           os << ns / 1'000'000'000.0 << " s";
        return os.str();
    }

    std::string FormatPercent(double ratio)
    {
        std::ostringstream os;
        os << std::fixed << std::setprecision(1) << ratio * 100.0 << " %";
        return os.str();
    }

    std::int64_t ToNs(Benchmark::Clock::duration d)
    {
        return std::chrono::duration_cast<std::chrono::nanoseconds>(d).count();
    }
}

// ---------------------------------------------------------------- Stats

void Benchmark::Stats::Add(std::int64_t ns)
{
    lastNs   = ns;
    totalNs += ns;
    ++count;
    if (ns < minNs) minNs = ns;
    if (ns > maxNs) maxNs = ns;
}

void Benchmark::Stats::Reset()
{
    *this = Stats{};
}

double Benchmark::Stats::AvgNs() const
{
    return count == 0 ? 0.0
                      : static_cast<double>(totalNs) / static_cast<double>(count);
}

// ---------------------------------------------------------------- Benchmark

Benchmark::Benchmark(std::string name, std::chrono::milliseconds printInterval)
    : m_name(std::move(name))
    , m_printInterval(printInterval)
    , m_lastPrint(Clock::now())
{
}

void Benchmark::Start()
{
    m_running   = true;
    m_markIndex = 0;
    m_start     = Clock::now();   // en dernier : on ne mesure pas le code de Start()
    m_lastMark  = m_start;
}

void Benchmark::Mark(const std::string& label)
{
    const Clock::time_point now = Clock::now();   // en premier : on ne mesure pas le code de Mark()

    if (!m_running)
        return;                                   // Mark() hors Start()/Stop() : on ignore

    if (m_markIndex >= m_sections.size())
        m_sections.push_back({ label, Stats{} }); // premier passage : on crée le tronçon
    else
        assert(m_sections[m_markIndex].name == label
               && "Benchmark::Mark : les Mark doivent etre appeles dans le meme ordre a chaque passage");

    m_sections[m_markIndex].stats.Add(ToNs(now - m_lastMark));
    ++m_markIndex;

    // Un seul Clock::now() : la fin de ce tronçon est le début du suivant,
    // donc la somme des tronçons correspond au total.
    m_lastMark = now;
}

void Benchmark::Stop()
{
    const Clock::time_point end = Clock::now();   // en premier : on ne mesure pas le code de Stop()

    if (!m_running)
        return;                                   // Stop() sans Start() : on ignore
    m_running = false;

    m_total.Add(ToNs(end - m_start));

    if (end - m_lastPrint >= m_printInterval)
    {
        Print();
        ResetStats();
        m_lastPrint = Clock::now();
    }
}

void Benchmark::Print() const
{
    // Largeur de la colonne des noms : le plus long nom, au moins "Total"
    std::size_t nameWidth = 5;
    for (const Section& s : m_sections)
        nameWidth = std::max(nameWidth, s.name.size());
    const int nw = static_cast<int>(nameWidth) + 2;
    const int cw = 14;

    const double totalAvg = m_total.AvgNs();

    auto printRow = [&](const std::string& name, const Stats& st, double ratio)
    {
        std::cout << "  " << std::left  << std::setw(nw) << name
                  << std::right
                  << std::setw(cw) << FormatDuration(st.AvgNs())
                  << std::setw(cw) << FormatDuration(static_cast<double>(st.count ? st.minNs : 0))
                  << std::setw(cw) << FormatDuration(static_cast<double>(st.maxNs))
                  << std::setw(10) << FormatPercent(ratio)
                  << '\n';
    };

    std::cout << "[" << m_name << "] " << m_total.count << " mesure(s)\n";
    std::cout << "  " << std::left  << std::setw(nw) << "Tache"
              << std::right
              << std::setw(cw) << "moyenne"
              << std::setw(cw) << "min"
              << std::setw(cw) << "max"
              << std::setw(10) << "part"
              << '\n';

    for (const Section& s : m_sections)
        printRow(s.name, s.stats, totalAvg > 0.0 ? s.stats.AvgNs() / totalAvg : 0.0);

    printRow("Total", m_total, 1.0);
    std::cout << std::left;   // on remet l'alignement par défaut
}

void Benchmark::ResetStats()
{
    m_total.Reset();
    for (Section& s : m_sections)
        s.stats.Reset();      // on garde les noms : l'ordre des Mark ne change pas
}