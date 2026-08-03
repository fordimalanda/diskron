# ==============================================================================
# Configuration des protocoles matériels (NVMe, ATA, SCSI, USB)
# ==============================================================================

target_sources(diskron_core PRIVATE
    nvme.cpp
    ata.cpp
    scsi.cpp
    usb_vsc.cpp
)