/**
 * @file posix_utils.cpp
 * @brief Common POSIX Utility Implementations shared by Linux & macOS.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#if defined(__unix__) || defined(__APPLE__) || defined(__POSIX__)

#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <cerrno>

#include "diskron/errors.h"
#include "diskron/types.h"

namespace diskron::core::os::posix {

/**
 * @brief Allocation de mémoire alignée sur les limites de secteurs (Requis pour Direct I/O via O_DIRECT).
 */
void* allocate_aligned_buffer(size_t alignment, size_t size) noexcept {
    if (alignment == 0 || (alignment & (alignment - 1)) != 0) {
        // L'alignement doit être une puissance de 2 (ex: 512, 4096)
        return nullptr;
    }

    void* ptr = nullptr;
    if (::posix_memalign(&ptr, alignment, size) != 0) {
        return nullptr;
    }

    return ptr;
}

/**
 * @brief Libération d'un tampon de mémoire aligné.
 */
void free_aligned_buffer(void* ptr) noexcept {
    if (ptr) {
        ::free(ptr);
    }
}

/**
 * @brief Vérifie si un pointeur de mémoire et une taille respectent l'alignement matériel requis.
 */
bool is_buffer_aligned(const void* ptr, size_t alignment) noexcept {
    if (!ptr || alignment == 0) return false;
    return (reinterpret_cast<uintptr_t>(ptr) % alignment) == 0;
}

/**
 * @brief Convertit les erreurs errno standards de POSIX vers les codes d'erreur de DISKRON.
 */
diskron_error_t map_errno_to_diskron_error(int err_num) noexcept {
    switch (err_num) {
        case 0:
            return DISKRON_SUCCESS;
        case EACCES:
        case EPERM:
            return DISKRON_ERR_ACCESS_DENIED;
        case ENOENT:
            return DISKRON_ERR_DEVICE_NOT_FOUND;
        case EBUSY:
        case ETXTBSY:
            return DISKRON_ERR_DEVICE_BUSY;
        case EIO:
            return DISKRON_ERR_IO_FAILURE;
        case EINVAL:
            return DISKRON_ERR_INVALID_ARGUMENT;
        case ENOMEM:
            return DISKRON_ERR_OUT_OF_MEMORY;
        default:
            return DISKRON_ERR_UNKNOWN;
    }
}

/**
 * @brief Applique un verrou exclusif au niveau du descripteur de fichier via fcntl.
 */
diskron_error_t lock_file_descriptor(int fd) noexcept {
    if (fd < 0) return DISKRON_ERR_INVALID_ARGUMENT;

    struct flock fl{};
    fl.l_type = F_WRLCK;    // Verrou exclusif en écriture
    fl.l_whence = SEEK_SET;
    fl.l_start = 0;
    fl.l_len = 0;           // Verrouille l'intégralité du fichier/périphérique

    if (::fcntl(fd, F_SETLK, &fl) == -1) {
        if (errno == EACCES || errno == EAGAIN) {
            return DISKRON_ERR_DEVICE_BUSY;
        }
        return map_errno_to_diskron_error(errno);
    }

    return DISKRON_SUCCESS;
}

/**
 * @brief Libère le verrou d'un descripteur de fichier.
 */
diskron_error_t unlock_file_descriptor(int fd) noexcept {
    if (fd < 0) return DISKRON_ERR_INVALID_ARGUMENT;

    struct flock fl{};
    fl.l_type = F_UNLCK;
    fl.l_whence = SEEK_SET;
    fl.l_start = 0;
    fl.l_len = 0;

    if (::fcntl(fd, F_SETLK, &fl) == -1) {
        return map_errno_to_diskron_error(errno);
    }

    return DISKRON_SUCCESS;
}

} // namespace diskron::core::os::posix

#endif // __unix__ || __APPLE__ || __POSIX__