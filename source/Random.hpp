#ifndef RANDOM
#define RANDOM

#include <random>

namespace random
{
    inline std::mt19937& Generator()
    {
        thread_local std::mt19937 gen{ std::random_device{}() };
        return gen;
    }

    inline float GetRandomFloat(float min, float max)
    {
        std::uniform_real_distribution<float> dis(min, max);
        return dis(Generator());
    }

    inline int GetRandomInt(int min, int max)
    {
        std::uniform_int_distribution<int> dis(min, max);
        return dis(Generator());
    }
}

#endif // !RANDOM
