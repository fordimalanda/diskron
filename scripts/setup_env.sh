#!/usr/bin/env bash
# ==============================================================================
# DISKRON - Environment Setup Script (Bash)
# ==============================================================================
set -e

echo -e "\033[1;32m[+] Initialisation de l'environnement DISKRON...\033[0m"

# Vérification des outils requises
for tool in cmake git gcc g++; do
    if ! command -v "$tool" &> /dev/null; then
        echo -e "\033[1;31m[-] Erreur: '$tool' est requis mais non installé.\033[0m"
        exit 1
    fi
done

echo -e "\033[1;36m[+] Mise à jour des sous-modules Git...\033[0m"
git submodule update --init --recursive

echo -e "\033[1;32m[✓] Environnement configuré avec succès.\033[0m"