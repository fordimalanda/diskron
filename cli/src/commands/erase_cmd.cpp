/**
 * @file erase_cmd.cpp
 * @brief DISKRON CLI Low-Level Wipe Command.
 */

#include <iostream>
#include <string>
#include "CLI/CLI.hpp"
#include "diskron/diskron.h"

namespace diskron::cli {
namespace ui { void render_progress(uint64_t processed, uint64_t total, uint64_t bytes_per_sec); }

void setup_erase_command(CLI::App& app) {
    auto erase_sub = app.add_subcommand("erase", "Effacement physique securise (DoD 5220.22-M / Zero-Fill)");

    static std::string target;
    static int pattern_id = 1;
    static bool force = false;

    erase_sub->add_option("-t,--target", target, "Chemin du disque (ex: \\\\.\\PhysicalDrive1 ou /dev/sdb)")->required();
    erase_sub->add_option("-p,--pattern", pattern_id, "Algorithme: 0=Quick Zero, 1=AVX Zero Fill, 2=DoD 3-Pass")->default_val(1);
    erase_sub->add_flag("-f,--force", force, "Bypass la confirmation utilisateur");

    erase_sub->callback([]() {
        if (!force) {
            std::cout << "[!] DANGER: Destruction definitive des donnees sur " << target << " ! Continuer ? (y/N): ";
            char answer;
            std::cin >> answer;
            if (answer != 'y' && answer != 'Y') {
                std::cout << "[-] Operation annulee.\n";
                return;
            }
        }

        auto cb = [](uint64_t processed, uint64_t total, uint64_t speed, void*) {
            ui::render_progress(processed, total, speed);
        };

        diskron_error_t res = diskron_format_device(target.c_str(), static_cast<diskron_erase_method_t>(pattern_id), cb, nullptr);
        if (res == DISKRON_SUCCESS) {
            std::cout << "[+] Disque efface avec succes.\n";
        } else {
            std::cerr << "[!] Erreur lors de l'effacement. Code: " << res << "\n";
        }
    });
}

} // namespace diskron::cli