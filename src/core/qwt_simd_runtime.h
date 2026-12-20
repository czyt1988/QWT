#ifndef QWT_SIMD_RUNTIME_H
#define QWT_SIMD_RUNTIME_H

#include <cstdlib>

/*
  Internal SIMD runtime selection shared by the core and plot libraries.
  This header is not installed and is not part of the public API.

  QWT_SIMD_X86 is defined by the build system for x86/x86-64 targets. The
  fallback below only keeps the header usable in standalone checks.
 */
#if !defined(QWT_SIMD_X86)
#if defined(_M_X64) || defined(_M_IX86) || defined(__x86_64__) || defined(__i386__)
#define QWT_SIMD_X86 1
#endif
#endif

#if defined(QWT_SIMD_X86)
#if defined(_MSC_VER)
#include <intrin.h>
#elif defined(__GNUC__) || defined(__clang__)
#include <cpuid.h>
#endif
#endif

namespace QwtSimd
{

/*!
  @brief Instruction set levels used by the internal dispatchers.
 */
enum Level
{
    Scalar = 0,
    Sse42  = 1,
    Avx2   = 2
};

/*!
  @brief Human readable name of a SIMD level.
 */
inline const char* levelName(Level level)
{
    switch (level) {
    case Sse42:
        return "sse42";
    case Avx2:
        return "avx2";
    default:
        return "scalar";
    }
}

#if defined(QWT_SIMD_X86)

inline unsigned long long readXcr0()
{
#if defined(_MSC_VER)
    return _xgetbv(0);
#elif defined(__GNUC__) || defined(__clang__)
    unsigned int eax = 0;
    unsigned int edx = 0;
    __asm__ __volatile__("xgetbv" : "=a"(eax), "=d"(edx) : "c"(0));
    return (static_cast< unsigned long long >(edx) << 32) | eax;
#else
    return 0;
#endif
}

inline bool cpuSupports(Level level, bool& avx2)
{
    unsigned int eax = 0, ebx = 0, ecx = 0, edx = 0;

#if defined(_MSC_VER)
    int regs[ 4 ] = { 0, 0, 0, 0 };
    __cpuid(regs, 0);
    const unsigned int maxLeaf = static_cast< unsigned int >(regs[ 0 ]);
    if (maxLeaf < 1)
        return false;

    __cpuid(regs, 1);
    eax = static_cast< unsigned int >(regs[ 0 ]);
    ebx = static_cast< unsigned int >(regs[ 1 ]);
    ecx = static_cast< unsigned int >(regs[ 2 ]);
    edx = static_cast< unsigned int >(regs[ 3 ]);
#else
    if (!__get_cpuid(0, &eax, &ebx, &ecx, &edx))
        return false;
    const unsigned int maxLeaf = eax;
    if (maxLeaf < 1 || !__get_cpuid(1, &eax, &ebx, &ecx, &edx))
        return false;
#endif

    const bool hasSse42 = (ecx & (1u << 20)) != 0;
    const bool hasOsxsave = (ecx & (1u << 27)) != 0;
    const bool hasAvx = (ecx & (1u << 28)) != 0;

    bool hasAvx2 = false;
    if (maxLeaf >= 7 && hasOsxsave && hasAvx) {
        const unsigned long long xcr0 = readXcr0();
        const bool osSavesYmm = (xcr0 & 0x6ull) == 0x6ull;

#if defined(_MSC_VER)
        __cpuidex(regs, 7, 0);
        ebx = static_cast< unsigned int >(regs[ 1 ]);
#else
        if (!__get_cpuid(7, &eax, &ebx, &ecx, &edx))
            ebx = 0;
#endif
        hasAvx2 = osSavesYmm && ((ebx & (1u << 5)) != 0);
    }

    avx2 = hasAvx2;
    if (level == Avx2)
        return hasAvx2;
    if (level == Sse42)
        return hasSse42;
    return true;
}

inline Level detectedHardwareLevel()
{
    bool avx2 = false;
    cpuSupports(Avx2, avx2);
    if (avx2)
        return Avx2;

    bool ignored = false;
    if (cpuSupports(Sse42, ignored))
        return Sse42;
    return Scalar;
}

#else

inline Level detectedHardwareLevel()
{
    return Scalar;
}

#endif

/*!
  @brief Hardware level selected before applying QWT_SIMD_LEVEL.
 */
inline Level hardwareLevel()
{
#if defined(QWT_SIMD_X86)
    static const Level level = detectedHardwareLevel();
    return level;
#else
    return Scalar;
#endif
}

inline int parseLevelText(const char* value)
{
    if (value == nullptr || value[ 0 ] == '\0')
        return -1;

    auto equalsIgnoreCase = [](const char* a, const char* b) {
        while (*a != '\0' && *b != '\0') {
            char ca = *a++;
            char cb = *b++;
            if (ca >= 'A' && ca <= 'Z')
                ca = static_cast< char >(ca - 'A' + 'a');
            if (cb >= 'A' && cb <= 'Z')
                cb = static_cast< char >(cb - 'A' + 'a');
            if (ca != cb)
                return false;
        }
        return *a == '\0' && *b == '\0';
    };

    if (equalsIgnoreCase(value, "scalar"))
        return Scalar;
    if (equalsIgnoreCase(value, "sse42"))
        return Sse42;
    if (equalsIgnoreCase(value, "avx2"))
        return Avx2;
    return -1;
}

inline int forcedLevelFromEnvironment()
{
#if defined(_MSC_VER)
    char* buffer = nullptr;
    size_t length = 0;
    if (_dupenv_s(&buffer, &length, "QWT_SIMD_LEVEL") != 0 || buffer == nullptr)
        return -1;
    const int result = parseLevelText(buffer);
    std::free(buffer);
    return result;
#else
    return parseLevelText(std::getenv("QWT_SIMD_LEVEL"));
#endif
}

/*!
  @brief Active SIMD level, clamped to the hardware capabilities.
  @details QWT_SIMD_LEVEL can force scalar, sse42 or avx2. The environment
           variable is read once; unsupported requests fall back to the next
           supported level. This is a diagnostics switch, not public API.
 */
inline Level activeLevel()
{
    static const Level level = []() -> Level {
        const Level hardware = hardwareLevel();
        const int forced = forcedLevelFromEnvironment();
        if (forced < 0)
            return hardware;

        const Level requested = static_cast< Level >(forced);
        return requested < hardware ? requested : hardware;
    }();
    return level;
}

inline const char* activeLevelName()
{
    return levelName(activeLevel());
}

}  // namespace QwtSimd

#endif  // QWT_SIMD_RUNTIME_H
