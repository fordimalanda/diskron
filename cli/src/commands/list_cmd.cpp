/**
 * @file list_cmd.cpp
 * @brief DISKRON CLI Device Enumeration Command.
 */

#include <iostream>
#include <vector>
#include <iomanip>
#include <format>
#include "CLI/CLI.hpp"
#include "diskron/diskron.h"

namespace diskron::cli {

static std::string format_bytes(uint64_t bytes) {
    constexpr double KB = 1024.0;
    constexpr double MB = KB * 1024.0;
    constexpr double GB = MB * 1024.0;
    constexpr double TB = GB * 1024.0;

    if (bytes >= TB) return std::format("{:.2f} TB", bytes / TB);
    if (bytes >= GB) return std::format("{:.2f} GB", bytes / GB);
    if (bytes >= MB) return std::format("{:.2f} MB", bytes / MB);
    if (bytes >= KB) return std::format("{:.2f} KB", bytes / KB);
    return std::format("{} Bytes", bytes);
}

static const char* bus_type_to_string(diskron_bus_type_t bus) {
    switch (bus) {
        case DISKRON_BUS_NVME:    return "NVMe";
        case DISKRON_BUS_SATA:    return "SATA/AHCI";
        case DISKRON_BUS_USB:     return "USB Storage";
        case DISKRON_BUS_SCSI:    return "SCSI";
        case DISKRON_BUS_SD_CARD: return "SD Card";
        default:                  return "Unknown";
    }
}

void setup_list_command(CLI::App& app) {
    auto list_sub = app.add_subcommand("list", "Lister tous les peripheriques de stockage physiques detectes");

    list_sub->callback([]() {
        std::cout << "[+] Balayage des materiels de stockage...\n\n";

        constexpr uint32_t MAX_DEVICES = 32;
        std::vector<diskron_device_info_t> devices(MAX_DEVICES);
        uint32_t device_count = 0;

        diskron_error_t result = diskron_enumerate_devices(devices.data(), MAX_DEVICES, &device_count);
        if (result != DISKRON_SUCCESS) {
            std::cerr << "[!] Echec du balayage (Code: " << static_cast<int>(result) << ")\n";
            return;
        }

        if (device_count == 0) {
            std::cout << "[-] Aucun disque physique detecte.\n";
            return;
        }

        std::cout << std::left
                  << std::setw(24) << "CHEMIN PERIPHERIQUE"
                  << std::setw(12) << "BUS"
                  << std::setw(14) << "CAPACITE"
                  << std::setw(12) << "SECTEUR"
                  << "MODELE / IDENTIFIANT\n";
        std::cout << std::string(80, '-') << "\n";

        for (uint32_t i = 0; i < device_count; ++i) {
            const auto& dev = devices[i];
            std::cout << std::left
                      << std::setw(24) << dev.device_path
                      << std::setw(12) << bus_type_to_string(dev.bus_type)
                      << std::setw(14) << format_bytes(dev.size_in_bytes)
                      << std::setw(12) << std::format("{} B", dev.sector_size)
                      << dev.model << "\n";
        }
        std::cout << std::string(80, '-') << "\n";
        std::cout << "Total disques trouves : " << device_count << "\n\n";
    });
}

} // namespace diskron::cli