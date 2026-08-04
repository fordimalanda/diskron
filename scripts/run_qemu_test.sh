#!/usr/bin/env bash
# ==============================================================================
# DISKRON - QEMU Virtual Disk Integration Testing
# ==============================================================================
set -e

DISK_IMG="build/test_virtual_disk.img"
DISK_SIZE="512M"

if [ ! -f "$DISK_IMG" ]; then
    echo "[+] Création d'un disque virtuel QEMU de $DISK_SIZE..."
    mkdir -p build
    qemu-img create -f raw "$DISK_IMG" "$DISK_SIZE"
fi

echo "[+] Lancement de l'environnement de test QEMU..."
echo "Disque virtuel créé : $DISK_IMG"