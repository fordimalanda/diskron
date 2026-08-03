/**
 * @file format_cmd.cpp
 * @brief DISKRON CLI Format / Erase Command Module.
 */

#include <iostream>
#include <string>
#include "CLI/CLI.hpp"
#include "diskron/diskron.h"

namespace diskron::cli {

void setup_format_command(CLI::App& app) {
    auto format_sub = app.add_subcommand("format", "Effacement sécurisé et formatage bas niveau d'un disque");

    static std::string device_path;
    static int erase_method_int = 0;
    static bool force_flag = false;

    format_sub->add_option("-t,--target", device_path, "Chemin absolu du disque cible (ex: /dev/sdb ou \\\\.\\PhysicalDrive1)")
               ->required();

    format_sub->add_option("-m,--method", erase_method_int, "Méthode: 0=Quick Zero, 1=Full Zero (AVX/NEON), 2=DoD 5220.22-M")
               ->default_val(0);

    format_sub->add_flag("-f,--force", force_flag, "Forcer le démontage sans demande de confirmation");

    format_sub->callback([]() {
        std::cout << "[*] Initialisation du processus d'effacement sur : " << device_path << std::endl;

        if (!force_flag) {
            std::cout << "[!] AVERTISSEMENT: TOUTES LES DONNÉES SERONT DÉTRUITES. Continuer ? (y/N): ";
            char choice;
            std::cin >> choice;
            if (choice != 'y' && choice != 'Y') {
                std::cout << "[-] Opération annulée par l'utilisateur." << std::endl;
                return;
            }
        }

        auto progress_cb = [](uint64_t processed, uint64_t total, uint64_t speed, void* user_data) {
            double percent = (static_cast<double>(processed) / static_cast<double>(total)) * 100.0;
            double speed_mb = static_cast<double>(speed) / (1024.0 * 1024.0);
            std::cout << "\r[>] Progression : " << percent << "% | Débit : " << speed_mb << " Mo/s" << std::flush;
        };

        diskron_error_t result = diskron_format_device(
            device_path.c_str(),
            static_cast<diskron_erase_method_t>(erase_method_int),
            progress_cb,
            nullptr
        );

        std::cout << std::endl;
        if (result == DISKRON_SUCCESS) {
            std::cout << "[+] Effacement et formatage bas niveau effectués avec succès." << std::endl;
        } else {
            std::cerr << "[!] Échec de l'opération. Code d'erreur : " << result << std::endl;
        }
    });
}

} // namespace diskron::cli