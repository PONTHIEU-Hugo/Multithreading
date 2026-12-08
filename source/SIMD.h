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

enum class SIMD_Level : uint8_t
{
    SCALAR = 0,
    MM128  = 1 << 0,
    MM256  = 1 << 1,
    MM512  = 1 << 2,
};

struct SIMD_Interface
{
private:
    static const uint8_t SIMD_MASK;

public:
    static bool IsAvailable(SIMD_Level level);

private:
    static uint8_t InitSIMDMask();
};

#endif