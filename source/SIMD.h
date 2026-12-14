#ifndef SIMD
#define SIMD

#include <cstdint>

#if defined(__clang__)
    #define COMPILER_CLANG 1
    #define COMPILER_NAME  "Clang"
#elif defined(_MSC_VER)
    #define COMPILER_MSVC  1
    #define COMPILER_NAME  "MSVC"
#elif defined(__GNUC__)
    #define COMPILER_GCC   1
    #define COMPILER_NAME  "GCC"
#else
    #error "Compilateur non supporte"
#endif

// Extensions GCC/Clang
#if defined(__GNUC__) || defined(__clang__)
    #define GNU_EXTENSIONS 1
#endif
// Interface MSVC
#if defined(_MSC_VER)
    #define MSVC_INTRINSICS 1
#endif

#if defined(GNU_EXTENSIONS)
    #define SIMD_TARGET_AVX2    __attribute__((target("avx2,fma")))
    #define SIMD_TARGET_AVX512  __attribute__((target("avx512f")))
#else
    #define SIMD_TARGET_AVX2
    #define SIMD_TARGET_AVX512
#endif

enum class SIMD_Level : uint8_t
{
    SCALAR = 0,
    MM128  = 1 << 0,
    MM256  = 1 << 1,
    MM512  = 1 << 2,

    COUNT,
};

struct SIMD_Interface
{
private:
    static const uint8_t SIMD_MASK;
    static uint8_t usedLevel;

public:
    static bool IsAvailable(SIMD_Level level);
    static SIMD_Level GetBest();
    template<typename T>
    static size_t GetStepSize(SIMD_Level level);
    template<typename T>
    static size_t GetStepSize();
    
    static void SetLevel(SIMD_Level level);

private:
    static uint8_t InitSIMDMask();
};

template <typename T>
inline size_t SIMD_Interface::GetStepSize(SIMD_Level level)
{
    switch (level)
    {
    case SIMD_Level::COUNT:
        return 1;
    case SIMD_Level::SCALAR:
        return 1;
    case SIMD_Level::MM128:
        return 16 / sizeof(T);
    case SIMD_Level::MM256:
        return 32 / sizeof(T);
    case SIMD_Level::MM512:
        return 64 / sizeof(T);
    
    default:
        return 1;
    }
}

template <typename T>
inline size_t SIMD_Interface::GetStepSize()
{
    switch (GetBest())
    {
    case SIMD_Level::COUNT:
        return 1;
    case SIMD_Level::SCALAR:
        return 1;
    case SIMD_Level::MM128:
        return 16 / sizeof(T);
    case SIMD_Level::MM256:
        return 32 / sizeof(T);
    case SIMD_Level::MM512:
        return 64 / sizeof(T);
    
    default:
        return 1;
    }
}

#endif