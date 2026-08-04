/**
 * @file cpu_id.cpp
 * @brief Runtime CPU Feature Detection Engine (AVX2, AVX512, NEON).
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include <cstdint>
#include <atomic>

#if defined(_MSC_VER)
    #include <intrin.h>
#elif defined(__x86_64__) || defined(_M_X64) || defined(__i386__) || defined(_M_IX86)
    #include <cpuid.h>
#endif

#if defined(__linux__) && defined(__aarch64__)
    #include <sys/auxv.h>
    #include <asm/hwcap.h>
#elif defined(__APPLE__) && defined(__aarch64__)
    #include <sys/sysctl.h>
#endif

namespace diskron::core::arch {

struct CPUCapabilities {
    bool has_avx2{ false };
    bool has_avx512f{ false };
    bool has_neon{ false };
};

static CPUCapabilities g_cpu_caps;
static std::atomic<bool> g_initialized{ false };

/**
 * @brief Détecte les jeux d'instructions supportés par le processeur hôte.
 */
void detect_cpu_features() noexcept {
    if (g_initialized.load(std::memory_order_relaxed)) return;

#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__) || defined(_M_IX86)
    #if defined(_MSC_VER)
        int cpu_info[4] = {0};
        __cpuid(cpu_info, 0);
        int num_ids = cpu_info[0];
        if (num_ids >= 7) {
            __cpuidex(cpu_info, 7, 0);
            g_cpu_caps.has_avx2 = (cpu_info[1] & (1 << 5)) != 0;
            g_cpu_caps.has_avx512f = (cpu_info[1] & (1 << 16)) != 0;
        }
    #else
        unsigned int eax = 0, ebx = 0, ecx = 0, edx = 0;
        if (__get_cpuid_count(7, 0, &eax, &ebx, &ecx, &edx)) {
            g_cpu_caps.has_avx2 = (ebx & (1 << 5)) != 0;
            g_cpu_caps.has_avx512f = (ebx & (1 << 16)) != 0;
        }
    #endif

#elif defined(__aarch64__) || defined(_M_ARM64)
    g_cpu_caps.has_neon = true; // NEON est obligatoire sur l'architecture ARM v8/v9 (64-bit)
#endif

    g_initialized.store(true, std::memory_order_release);
}

bool supports_avx2() noexcept {
    detect_cpu_features();
    return g_cpu_caps.has_avx2;
}

bool supports_avx512() noexcept {
    detect_cpu_features();
    return g_cpu_caps.has_avx512f;
}

bool supports_neon() noexcept {
    detect_cpu_features();
    return g_cpu_caps.has_neon;
}

} // namespace diskron::core::arch