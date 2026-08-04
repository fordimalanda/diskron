import 'package:flutter/material.dart';

class PartitionBar extends StatelessWidget {
  final List<Map<String, dynamic>> partitions;
  final int totalDiskBytes;

  const PartitionBar({
    super.key,
    required this.partitions,
    required this.totalDiskBytes,
  });

  static const List<Color> _palette = [
    Colors.blue,
    Colors.teal,
    Colors.orange,
    Colors.purple,
    Colors.green,
    Colors.amber,
    Colors.indigo,
  ];

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);

    if (partitions.isEmpty || totalDiskBytes <= 0) {
      return Container(
        height: 24,
        decoration: BoxDecoration(
          color: theme.colorScheme.surfaceContainerHighest,
          borderRadius: BorderRadius.circular(6),
        ),
        child: const Center(
          child: Text(
            'Espace non alloué ou inconnu',
            style: TextStyle(fontSize: 11, fontWeight: FontWeight.w500),
          ),
        ),
      );
    }

    return Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        // Jauge segmentée
        ClipRRect(
          borderRadius: BorderRadius.circular(8),
          child: Container(
            height: 24,
            color: theme.colorScheme.surfaceContainerHighest,
            child: Row(
              children: partitions.asMap().entries.map((entry) {
                final index = entry.key;
                final part = entry.value;
                final partSize = (part['sizeInBytes'] as num?)?.toInt() ?? 0;
                final flexRatio = (partSize / totalDiskBytes * 1000).clamp(1, 1000).toInt();
                final color = _palette[index % _palette.length];

                return Expanded(
                  flex: flexRatio,
                  child: Tooltip(
                    message: '${part['label'] ?? "Partition"} (${part['fileSystem']}) - ${(partSize / totalDiskBytes * 100).toStringAsFixed(1)}%',
                    child: Container(
                      margin: const EdgeInsets.symmetric(horizontal: 1),
                      color: color,
                    ),
                  ),
                );
              }).toList(),
            ),
          ),
        ),
        const SizedBox(height: 8),

        // Légende explicative
        Wrap(
          spacing: 12,
          runSpacing: 6,
          children: partitions.asMap().entries.map((entry) {
            final index = entry.key;
            final part = entry.value;
            final label = part['label'].toString().isNotEmpty
                ? part['label'].toString()
                : 'Part ${index + 1}';
            final fs = part['fileSystem'].toString();
            final color = _palette[index % _palette.length];

            return Row(
              mainAxisSize: MainAxisSize.min,
              children: [
                Container(
                  width: 10,
                  height: 10,
                  decoration: BoxDecoration(
                    color: color,
                    shape: BoxShape.circle,
                  ),
                ),
                const SizedBox(width: 4),
                Text(
                  '$label ($fs)',
                  style: theme.textTheme.bodySmall,
                ),
              ],
            );
          }).toList(),
        ),
      ],
    );
  }
}