import 'package:flutter/material.dart';

class DiskCard extends StatelessWidget {
  final Map<String, dynamic> device;
  final VoidCallback? onTap;
  final VoidCallback? onWipePressed;

  const DiskCard({
    super.key,
    required this.device,
    this.onTap,
    this.onWipePressed,
  });

  String _formatBytes(int bytes) {
    const kb = 1024.0;
    const mb = kb * 1024.0;
    const gb = mb * 1024.0;
    const tb = gb * 1024.0;

    if (bytes >= tb) return '${(bytes / tb).toStringAsFixed(2)} TB';
    if (bytes >= gb) return '${(bytes / gb).toStringAsFixed(2)} GB';
    if (bytes >= mb) return '${(bytes / mb).toStringAsFixed(2)} MB';
    if (bytes >= kb) return '${(bytes / kb).toStringAsFixed(2)} KB';
    return '$bytes B';
  }

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    final sizeInBytes = (device['sizeInBytes'] as num?)?.toInt() ?? 0;
    final model = device['model']?.toString().isNotEmpty == true
        ? device['model'].toString()
        : 'Disque inconnu';
    final path = device['path']?.toString() ?? '/dev/null';
    final serial = device['serial']?.toString() ?? 'N/A';
    final isRemovable = device['isRemovable'] as bool? ?? false;

    return Card(
      elevation: 1.5,
      child: InkWell(
        onTap: onTap,
        borderRadius: BorderRadius.circular(12),
        child: Padding(
          padding: const EdgeInsets.all(16.0),
          child: Row(
            children: [
              // Icône du type de disque (Removible / Fixe)
              Container(
                padding: const EdgeInsets.all(12),
                decoration: BoxDecoration(
                  color: isRemovable
                      ? theme.colorScheme.tertiaryContainer
                      : theme.colorScheme.primaryContainer,
                  borderRadius: BorderRadius.circular(12),
                ),
                child: Icon(
                  isRemovable ? Icons.usb_rounded : Icons.storage_rounded,
                  size: 32,
                  color: isRemovable
                      ? theme.colorScheme.onTertiaryContainer
                      : theme.colorScheme.onPrimaryContainer,
                ),
              ),
              const SizedBox(width: 16),

              // Informations détaillées sur le matériel
              Expanded(
                child: Column(
                  crossAxisAlignment: CrossAxisAlignment.start,
                  children: [
                    Row(
                      children: [
                        Expanded(
                          child: Text(
                            model,
                            style: theme.textTheme.titleMedium?.copyWith(
                              fontWeight: FontWeight.bold,
                            ),
                            overflow: TextOverflow.ellipsis,
                          ),
                        ),
                        if (isRemovable)
                          Padding(
                            padding: const EdgeInsets.only(left: 8.0),
                            child: Chip(
                              label: const Text('Amovible'),
                              visualDensity: VisualDensity.compact,
                              padding: EdgeInsets.zero,
                              labelStyle: theme.textTheme.labelSmall,
                            ),
                          ),
                      ],
                    ),
                    const SizedBox(height: 4),
                    Text(
                      'Chemin : $path  |  S/N : $serial',
                      style: theme.textTheme.bodySmall?.copyWith(
                        color: theme.colorScheme.outline,
                      ),
                    ),
                  ],
                ),
              ),
              const SizedBox(width: 16),

              // Capacité et action rapide
              Column(
                crossAxisAlignment: CrossAxisAlignment.end,
                children: [
                  Text(
                    _formatBytes(sizeInBytes),
                    style: theme.textTheme.titleLarge?.copyWith(
                      fontWeight: FontWeight.bold,
                      color: theme.colorScheme.primary,
                    ),
                  ),
                  if (onWipePressed != null) ...[
                    const SizedBox(height: 6),
                    OutlinedButton.icon(
                      style: OutlinedButton.styleFrom(
                        foregroundColor: Colors.redAccent,
                        side: const BorderSide(color: Colors.redAccent),
                        visualDensity: VisualDensity.compact,
                      ),
                      onPressed: onWipePressed,
                      icon: const Icon(Icons.cleaning_services_rounded, size: 16),
                      label: const Text('Effacer'),
                    ),
                  ],
                ],
              ),
            ],
          ),
        ),
      ),
    );
  }
}