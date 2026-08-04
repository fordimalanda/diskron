/**
 * @file inspect_cmd.cpp
 * @brief DISKRON CLI S.M.A.R.T. Inspection Command.
 */

#include <iostream>
#include <string>
#include "CLI/CLI.hpp"
#include "diskron/diskron.h"

namespace diskron::cli {

void setup_inspect_command(CLI::App& app) {
    auto inspect_sub = app.add_subcommand("inspect", "Afficher l'etat de sante S.M.A.R.T. et la geometrie d'un disque");

    static std::string target;
    inspect_sub->add_option("-t,--target", target, "Chemin du disque cible")->required();

    inspect_sub->callback([]() {
        std::cout << "[*] Inspection S.M.A.R.T. en cours sur " << target << "...\n";
        // Appel des API S.M.A.R.T. du Core a venir
    });
}

} // namespace diskron::cli