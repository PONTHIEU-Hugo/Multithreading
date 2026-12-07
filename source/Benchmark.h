#ifndef BENCHMARK
#define BENCHMARK
#include <chrono>
#include <iostream>

class Benchmark {
public:
    Benchmark() = default;

    void start();

    void stop();

    void getDelay();

private:
    std::chrono::high_resolution_clock::time_point start_;
    std::chrono::high_resolution_clock::time_point end_;
};

#endif