/**
 * @file buffer_pool.cpp
 * @brief Aligned Memory Allocation Subsystem for High-Throughput Direct I/O.
 */

#include <cstdlib>
#include <new>
#include <cstdint>
#include <system_error>

#if defined(_WIN32)
    #include <windows.h>
#else
    #include <stdlib.h>
#endif

namespace diskron::core::utils {

/**
 * @brief Allocates heap memory aligned to 4K boundaries for SIMD / Direct I/O operations.
 * @param size_bytes Total allocation size (must be a multiple of sector size).
 * @return Pointer to aligned block.
 */
void* allocate_aligned_buffer(size_t size_bytes, size_t alignment = 4096) {
    if (size_bytes == 0) return nullptr;

#if defined(_WIN32)
    void* ptr = _aligned_malloc(size_bytes, alignment);
    if (!ptr) {
        throw std::bad_alloc();
    }
    return ptr;
#else
    void* ptr = nullptr;
    if (posix_memalign(&ptr, alignment, size_bytes) != 0) {
        throw std::bad_alloc();
    }
    return ptr;
#endif
}

/**
 * @brief Frees aligned buffer memory.
 */
void free_aligned_buffer(void* ptr) noexcept {
    if (!ptr) return;

#if defined(_WIN32)
    _aligned_free(ptr);
#else
    free(ptr);
#endif
}

} // namespace diskron::core::utils