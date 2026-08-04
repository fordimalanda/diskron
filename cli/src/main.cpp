/**
 * @file main.cpp
 * @brief DISKRON CLI Entry Point Application.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include <iostream>
#include <CLI/CLI.hpp>
#include "diskron/diskron.h"

// Forward declarations des fonctions de configuration de commandes
namespace diskron::cli {
    void setup_list_command(CLI::App& app);
    void setup_format_command(CLI::App& app);
    void setup_erase_command(CLI::App& app);
    void setup_inspect_command(CLI::App& app);
}

int main(int argc, char** argv) {
    CLI::App app{"DISKRON CLI — Advanced Low-Level Storage Management Utility"};

    app.require_subcommand(1); // Exige au moins une sous-commande (ex: diskron list)

    // Initialisation des sous-commandes
    diskron::cli::setup_list_command(app);
    diskron::cli::setup_format_command(app);
    diskron::cli::setup_erase_command(app);
    diskron::cli::setup_inspect_command(app);

    CLI11_PARSE(app, argc, argv);

    // Initialisation du moteur C bas-niveau avec verification des privileges
    diskron_error_t init_res = diskron_init();
    if (init_res == DISKRON_ERROR_ACCESS_DENIED) {
        std::cerr << "[!] CRITICAL ERROR: Access Denied.\n"
                  << "    DISKRON requires Root (sudo) or Administrator privileges to run.\n";
        return 1;
    } else if (init_res != DISKRON_SUCCESS) {
        std::cerr << "[!] CRITICAL ERROR: Failed to initialize DISKRON Engine (Code: "
                  << static_cast<int>(init_res) << ").\n";
        return 1;
    }

    // Le callback de la sous-commande selectionnee est execute ici automatiquement par CLI11

    diskron_shutdown();
    return 0;
}