#include "Benchmark.h"
#ifdef BENCHMARK

void Benchmark::start()
{
    start_ = std::chrono::high_resolution_clock::now();
}

void Benchmark::stop()
{
    end_ = std::chrono::high_resolution_clock::now();
}

void Benchmark::getDelay()
{
    auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end_ - start_).count();

    std::cout << "Temps ecoule :\n";
    std::cout << "  " << ns << " ns\n";
    std::cout << "  " << ns / 1000.0 << " us\n";
    std::cout << "  " << ns / 1'000'000.0 << " ms\n";
    std::cout << "  " << ns / 1'000'000'000.0 << " s\n";
}

#endif