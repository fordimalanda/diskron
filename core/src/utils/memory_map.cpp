/**
 * @file memory_map.cpp
 * @brief High-Performance Cross-Platform Zero-Copy Memory Mapping Abstraction.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include <cstdint>
#include <cstddef>

#if defined(_WIN32) || defined(_WIN64)
    #define WIN32_LEAN_AND_MEAN
    #include <windows.h>
#else
    #include <sys/mman.h>
    #include <sys/stat.h>
    #include <fcntl.h>
    #include <unistd.h>
#endif

#include "diskron/types.h"
#include "diskron/errors.h"

namespace diskron::core::utils {

class MemoryMappedFile {
public:
    MemoryMappedFile() = default;
    ~MemoryMappedFile() { close(); }

    diskron_error_t open_readonly(const char* filepath, size_t& out_size) {
        if (!filepath) return DISKRON_ERR_INVALID_ARGUMENT;

#if defined(_WIN32) || defined(_WIN64)
        m_file_handle = CreateFileA(
            filepath, GENERIC_READ, FILE_SHARE_READ,
            NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL
        );

        if (m_file_handle == INVALID_HANDLE_VALUE) {
            return DISKRON_ERR_IO_READ;
        }

        LARGE_INTEGER filesize;
        if (!GetFileSizeEx(m_file_handle, &filesize)) {
            CloseHandle(m_file_handle);
            m_file_handle = INVALID_HANDLE_VALUE;
            return DISKRON_ERR_IO_READ;
        }
        m_size = static_cast<size_t>(filesize.QuadPart);

        m_map_handle = CreateFileMappingA(m_file_handle, NULL, PAGE_READONLY, 0, 0, NULL);
        if (!m_map_handle) {
            CloseHandle(m_file_handle);
            m_file_handle = INVALID_HANDLE_VALUE;
            return DISKRON_ERR_OUT_OF_MEMORY;
        }

        m_data = MapViewOfFile(m_map_handle, FILE_MAP_READ, 0, 0, 0);
        if (!m_data) {
            CloseHandle(m_map_handle);
            CloseHandle(m_file_handle);
            m_map_handle = NULL;
            m_file_handle = INVALID_HANDLE_VALUE;
            return DISKRON_ERR_OUT_OF_MEMORY;
        }
#else
        m_fd = ::open(filepath, O_RDONLY);
        if (m_fd < 0) return DISKRON_ERR_IO_READ;

        struct stat st{};
        if (::fstat(m_fd, &st) < 0) {
            ::close(m_fd);
            m_fd = -1;
            return DISKRON_ERR_IO_READ;
        }
        m_size = static_cast<size_t>(st.st_size);

        m_data = ::mmap(nullptr, m_size, PROT_READ, MAP_SHARED, m_fd, 0);
        if (m_data == MAP_FAILED) {
            m_data = nullptr;
            ::close(m_fd);
            m_fd = -1;
            return DISKRON_ERR_OUT_OF_MEMORY;
        }
#endif

        out_size = m_size;
        return DISKRON_SUCCESS;
    }

    void close() noexcept {
#if defined(_WIN32) || defined(_WIN64)
        if (m_data) {
            UnmapViewOfFile(m_data);
            m_data = nullptr;
        }
        if (m_map_handle) {
            CloseHandle(m_map_handle);
            m_map_handle = NULL;
        }
        if (m_file_handle != INVALID_HANDLE_VALUE) {
            CloseHandle(m_file_handle);
            m_file_handle = INVALID_HANDLE_VALUE;
        }
#else
        if (m_data) {
            ::munmap(m_data, m_size);
            m_data = nullptr;
        }
        if (m_fd >= 0) {
            ::close(m_fd);
            m_fd = -1;
        }
#endif
        m_size = 0;
    }

    [[nodiscard]] const uint8_t* data() const noexcept {
        return static_cast<const uint8_t*>(m_data);
    }

    [[nodiscard]] size_t size() const noexcept { return m_size; }

private:
    void* m_data{ nullptr };
    size_t m_size{ 0 };

#if defined(_WIN32) || defined(_WIN64)
    HANDLE m_file_handle{ INVALID_HANDLE_VALUE };
    HANDLE m_map_handle{ NULL };
#else
    int m_fd{ -1 };
#endif
};

} // namespace diskron::core::utils