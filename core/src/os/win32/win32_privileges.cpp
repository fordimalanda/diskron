/**
 * @file win32_privileges.cpp
 * @brief Management of Win32 Security Tokens & Administrator Privileges.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#if defined(_WIN32)

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>
#include "diskron/errors.h"

namespace diskron::core::os::win32 {

/**
 * @brief Vérifie si le processus actuel s'exécute avec les droits Administrateur.
 */
bool is_running_as_admin() {
    BOOL is_admin = FALSE;
    PSID admin_group = NULL;
    SID_IDENTIFIER_AUTHORITY nt_authority = SECURITY_NT_AUTHORITY;

    if (::AllocateAndInitializeSid(
            &nt_authority, 2,
            SECURITY_BUILTIN_DOMAIN_RID,
            DOMAIN_ALIAS_RID_ADMINS,
            0, 0, 0, 0, 0, 0,
            &admin_group)) {
        ::CheckTokenMembership(NULL, admin_group, &is_admin);
        ::FreeSid(admin_group);
    }

    return is_admin == TRUE;
}

/**
 * @brief Active les privilèges nécessaires pour manipuler les structures bas niveau des volumes et disques.
 */
diskron_error_t enable_raw_disk_privileges() {
    HANDLE token_handle = NULL;
    if (!::OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &token_handle)) {
        return DISKRON_ERR_ACCESS_DENIED;
    }

    LTOKEN_PRIVILEGES tp;
    TOKEN_PRIVILEGES old_tp;
    DWORD dw_size = sizeof(TOKEN_PRIVILEGES);
    LUID luid;

    if (!::LookupPrivilegeValue(NULL, SE_MANAGE_VOLUME_NAME, &luid)) {
        ::CloseHandle(token_handle);
        return DISKRON_ERR_ACCESS_DENIED;
    }

    tp.PrivilegeCount = 1;
    tp.Privileges[0].Luid = luid;
    tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

    if (!::AdjustTokenPrivileges(token_handle, FALSE, &tp, sizeof(TOKEN_PRIVILEGES), &old_tp, &dw_size)) {
        ::CloseHandle(token_handle);
        return DISKRON_ERR_ACCESS_DENIED;
    }

    ::CloseHandle(token_handle);
    return DISKRON_SUCCESS;
}

} // namespace diskron::core::os::win32

#endif // _WIN32