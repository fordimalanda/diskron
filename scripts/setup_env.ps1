# ==============================================================================
# DISKRON - Environment Setup Script (Windows PowerShell)
# ==============================================================================
$ErrorActionPreference = "Stop"

Write-Host "[+] Initialisation de l'environnement DISKRON..." -ForegroundColor Green

# Vérification des outils essentiels
$tools = @("cmake", "git")
foreach ($tool in $tools) {
    if (-not (Get-Command $tool -ErrorAction SilentlyContinue)) {
        Write-Error "[-] Erreur : '$tool' n'est pas installé ou manquant dans le PATH."
        exit 1
    }
}

# Initialisation/Mise à jour des sous-modules git (third_party)
Write-Host "[+] Vérification des sous-modules Git..." -ForegroundColor Cyan
git submodule update --init --recursive

Write-Host "[✓] Environnement prêt ! Vous pouvez compiler avec 'python scripts/build.py'" -ForegroundColor Green