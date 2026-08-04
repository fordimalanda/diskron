#!/usr/bin/env python3
"""
DISKRON - Universal Build Script
"""
import sys
import subprocess
import argparse
from pathlib import Path

ROOT_DIR = Path(__file__).parent.parent.resolve()

def run_cmd(cmd, cwd=ROOT_DIR):
    print(f"[CMD] {' '.join(cmd)}")
    res = subprocess.run(cmd, cwd=cwd)
    if res.returncode != 0:
        print(f"[-] Erreur lors de l'exécution de: {' '.join(cmd)}")
        sys.exit(res.returncode)

def main():
    parser = argparse.ArgumentParser(description="DISKRON Suite Orchestrateur de Build")
    parser.add_argument("--config", choices=["Debug", "Release"], default="Release", help="Mode de compilation")
    parser.add_argument("--clean", action="store_true", help="Nettoyer le dossier de build avant compilation")
    parser.add_argument("--target", default="all", help="Cible spécifique à compiler (ex: diskron_cli, diskron_core)")
    args = parser.parse_args()

    build_dir = ROOT_DIR / "build" / args.config.lower()

    if args.clean and build_dir.exists():
        import shutil
        print(f"[+] Nettoyage de {build_dir}...")
        shutil.rmtree(build_dir)

    # Generation CMake
    run_cmd(["cmake", "-B", str(build_dir), "-S", str(ROOT_DIR), f"-DCMAKE_BUILD_TYPE={args.config}"])
    
    # Compilation
    run_cmd(["cmake", "--build", str(build_dir), "--config", args.config, "--target", args.target])

    print(f"\n[✓] Compilation terminée avec succès dans : {build_dir}")

if __name__ == "__main__":
    main()