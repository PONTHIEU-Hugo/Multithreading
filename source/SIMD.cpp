#include "SIMD.h"
#ifdef SIMD

#ifdef MSVC_INTRINSICS
#include <intrin.h>
#endif

const uint8_t SIMD_Interface::SIMD_MASK = SIMD_Interface::InitSIMDMask();
uint8_t SIMD_Interface::usedLevel = static_cast<uint8_t>(SIMD_Level::COUNT);

bool SIMD_Interface::IsAvailable(SIMD_Level level)
{
    if(level == SIMD_Level::SCALAR)
        return true;
    return (SIMD_MASK & static_cast<uint8_t>(level)) != 0;
}

SIMD_Level SIMD_Interface::GetBest()
{
    if(usedLevel != static_cast<uint8_t>(SIMD_Level::COUNT))
        return static_cast<SIMD_Level>(usedLevel);

    if((SIMD_MASK & static_cast<uint8_t>(SIMD_Level::MM512)) != 0)
        return SIMD_Level::MM512;
    if((SIMD_MASK & static_cast<uint8_t>(SIMD_Level::MM256)) != 0)
        return SIMD_Level::MM256;
    if((SIMD_MASK & static_cast<uint8_t>(SIMD_Level::MM128)) != 0)
        return SIMD_Level::MM128;
    return SIMD_Level::SCALAR;
}

void SIMD_Interface::SetLevel(SIMD_Level level)
{ 
    if(IsAvailable(level) == false) return;

    usedLevel = static_cast<uint8_t>(level); 
}

uint8_t SIMD_Interface::InitSIMDMask()
{
    uint8_t result = 0;

#if defined(MSVC_INTRINSICS)
    // MSVC et clang-cl : on interroge le processeur directement avec CPUID
    int regs[4] = { 0, 0, 0, 0 };   // EAX, EBX, ECX, EDX

    __cpuidex(regs, 0, 0);
    const int maxLeaf = regs[0];
    if(maxLeaf < 1)
        return result;

    // Feuille 1 : SSE4.2, FMA, AVX, OSXSAVE (dans ECX)
    __cpuidex(regs, 1, 0);
    const bool cpuSSE42  = (regs[2] & (1 << 20)) != 0;
    const bool cpuFMA    = (regs[2] & (1 << 12)) != 0;
    const bool cpuAVX    = (regs[2] & (1 << 28)) != 0;
    const bool osXSAVE   = (regs[2] & (1 << 27)) != 0;

    // Le systeme d'exploitation sauvegarde-t-il les registres YMM / ZMM ?
    bool osAVX    = false;
    bool osAVX512 = false;
    if(osXSAVE)
    {
        const unsigned long long xcr0 = _xgetbv(0);
        osAVX    = (xcr0 & 0x6)  == 0x6;    // XMM + YMM
        osAVX512 = (xcr0 & 0xE6) == 0xE6;   // XMM + YMM + opmask + ZMM
    }

    // Feuille 7 : AVX2, AVX-512F (dans EBX)
    bool cpuAVX2    = false;
    bool cpuAVX512F = false;
    if(maxLeaf >= 7)
    {
        __cpuidex(regs, 7, 0);
        cpuAVX2    = (regs[1] & (1 << 5))  != 0;
        cpuAVX512F = (regs[1] & (1 << 16)) != 0;
    }

    if(cpuSSE42)
        result |= static_cast<uint8_t>(SIMD_Level::MM128);
    if(cpuAVX && cpuAVX2 && cpuFMA && osAVX)
        result |= static_cast<uint8_t>(SIMD_Level::MM256);
    if(cpuAVX512F && osAVX512)
        result |= static_cast<uint8_t>(SIMD_Level::MM512);

#elif defined(GNU_EXTENSIONS)
    __builtin_cpu_init();
    if(__builtin_cpu_supports("sse4.2"))
        result |= static_cast<uint8_t>(SIMD_Level::MM128);
    if(__builtin_cpu_supports("avx2") && __builtin_cpu_supports("fma"))
        result |= static_cast<uint8_t>(SIMD_Level::MM256);
    if(__builtin_cpu_supports("avx512f"))
        result |= static_cast<uint8_t>(SIMD_Level::MM512);
#endif

    return result;
}

#endif