/**
 * @file main.cpp
 * @brief DISKRON CLI Entry Point application.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include "diskron/diskron.h"

#include <CLI/CLI.hpp>
#include <iostream>
#include <vector>
#include <format>
#include <iomanip>

// Helper pour formater la taille des octets de façon lisible (ex: 500 GB)
std::string format_bytes(uint64_t bytes) {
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

const char* bus_type_to_string(diskron_bus_type_t bus) {
    switch (bus) {
        case DISKRON_BUS_NVME:    return "NVMe";
        case DISKRON_BUS_SATA:    return "SATA/AHCI";
        case DISKRON_BUS_USB:     return "USB Storage";
        case DISKRON_BUS_SCSI:    return "SCSI";
        case DISKRON_BUS_SD_CARD: return "SD Card";
        default:                  return "Unknown";
    }
}

int main(int argc, char** argv) {
    CLI::App app{"DISKRON CLI — Advanced Low-Level Storage Management Utility"};
    
    bool flag_list = false;
    app.add_flag("-l,--list", flag_list, "Enumerate and display all physical storage devices");

    CLI11_PARSE(app, argc, argv);

    std::cout << "=======================================================\n";
    std::cout << " DISKRON CLI Engine v1.0.0 (C++23 Core Driver)\n";
    std::cout << "=======================================================\n\n";

    // 1. Initialisation du moteur et contrôle d'élévation
    diskron_error_t init_res = diskron_init();
    if (init_res == DISKRON_ERROR_ACCESS_DENIED) {
        std::cerr << "[!] CRITICAL ERROR: Access Denied.\n";
        std::cerr << "    DISKRON requires Root (sudo) or Administrator privileges to run.\n";
        return 1;
    } else if (init_res != DISKRON_SUCCESS) {
        std::cerr << "[!] CRITICAL ERROR: Failed to initialize DISKRON Engine (Code: " 
                  << static_cast<int>(init_res) << ").\n";
        return 1;
    }

    std::cout << "[+] DISKRON Core Engine initialized successfully.\n";

    // 2. Traitement de la commande list (-l / --list)
    if (flag_list || argc == 1) {
        std::cout << "[+] Scanning physical storage devices...\n\n";

        constexpr uint32_t MAX_DEVICES = 32;
        std::vector<diskron_device_info_t> devices(MAX_DEVICES);
        uint32_t device_count = 0;

        diskron_error_t enum_res = diskron_enumerate_devices(devices.data(), MAX_DEVICES, &device_count);

        if (enum_res != DISKRON_SUCCESS) {
            std::cerr << "[!] Error enumerating devices. Code: " << static_cast<int>(enum_res) << "\n";
            diskron_shutdown();
            return 1;
        }

        if (device_count == 0) {
            std::cout << "[-] No accessible physical storage devices found.\n";
        } else {
            std::cout << std::left 
                      << std::setw(24) << "DEVICE PATH" 
                      << std::setw(12) << "BUS TYPE" 
                      << std::setw(14) << "CAPACITY" 
                      << std::setw(12) << "SECTOR" 
                      << "MODEL / IDENTIFIER\n";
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
            std::cout << "Total Devices Discovered: " << device_count << "\n\n";
        }
    }

    diskron_shutdown();
    return 0;
}