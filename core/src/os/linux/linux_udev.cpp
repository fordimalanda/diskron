/**
 * @file linux_udev.cpp
 * @brief Helper functions utilizing libudev to query Linux device properties.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#if defined(__linux__) && !defined(__ANDROID__)

#include <libudev.h>
#include <string>
#include "diskron/types.h"
#include "diskron/errors.h"

namespace diskron::core::os::linux_impl {

/**
 * @brief Extrait le modèle matériel et le numéro de série d'un périphérique udev.
 */
diskron_error_t get_udev_device_info(const char* syspath, std::string& out_vendor, std::string& out_model, std::string& out_serial) {
    struct udev* udev_ctx = udev_new();
    if (!udev_ctx) return DISKRON_ERR_UNKNOWN;

    struct udev_device* dev = udev_device_new_from_syspath(udev_ctx, syspath);
    if (!dev) {
        udev_unref(udev_ctx);
        return DISKRON_ERR_DEVICE_NOT_FOUND;
    }

    const char* vendor = udev_device_get_property_value(dev, "ID_VENDOR");
    const char* model = udev_device_get_property_value(dev, "ID_MODEL");
    const char* serial = udev_device_get_property_value(dev, "ID_SERIAL_SHORT");

    out_vendor = vendor ? vendor : "";
    out_model = model ? model : "Generic Storage";
    out_serial = serial ? serial : "N/A";

    udev_device_unref(dev);
    udev_unref(udev_ctx);

    return DISKRON_SUCCESS;
}

} // namespace diskron::core::os::linux_impl

#endif // __linux__