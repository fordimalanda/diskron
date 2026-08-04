import 'package:flutter/material.dart';
import '../../core/ffi/diskron_bridge.dart';
import 'format_wizard_screen.dart';
import 'smart_inspector_screen.dart';

class DiskDetailScreen extends StatefulWidget {
  final Map<String, dynamic> device;

  const DiskDetailScreen({super.key, required this.device});

  @override
  State<DiskDetailScreen> createState() => _DiskDetailScreenState();
}

class _DiskDetailScreenState extends State<DiskDetailScreen> {
  late Map<String, dynamic> _deviceInfo;
  List<Map<String, dynamic>> _partitions = [];
  bool _isLoadingPartitions = true;

  @override
  void initState() {
    super.initState();
    _deviceInfo = widget.device;
    _loadPartitions();
  }

  Future<void> _loadPartitions() async {
    setState(() => _isLoadingPartitions = true);
    
    final path = _deviceInfo['path'].toString();
    final parts = DiskronBridge.instance.getDiskPartitions(path);
    
    setState(() {
      _partitions = parts;
      _isLoadingPartitions = false;
    });
  }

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
    final sizeFormatted = _formatBytes((_deviceInfo['sizeInBytes'] as num).toInt());

    return Scaffold(
      appBar: AppBar(
        title: Text(_deviceInfo['model'].toString().isNotEmpty
            ? _deviceInfo['model'].toString()
            : 'Détails du disque'),
        actions: [
          IconButton(
            icon: const Icon(Icons.refresh_rounded),
            tooltip: 'Actualiser la structure',
            onPressed: _loadPartitions,
          ),
        ],
      ),
      body: SingleChildScrollView(
        padding: const EdgeInsets.all(24.0),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            // Carte d'aperçu global du disque
            Card(
              elevation: 2,
              child: Padding(
                padding: const EdgeInsets.all(20.0),
                child: Row(
                  children: [
                    Container(
                      padding: const EdgeInsets.all(16),
                      decoration: BoxDecoration(
                        color: theme.colorScheme.primaryContainer,
                        borderRadius: BorderRadius.circular(16),
                      ),
                      child: Icon(
                        Icons.dns_rounded,
                        size: 40,
                        color: theme.colorScheme.onPrimaryContainer,
                      ),
                    ),
                    const SizedBox(width: 20),
                    Expanded(
                      child: Column(
                        crossAxisAlignment: CrossAxisAlignment.start,
                        children: [
                          Text(
                            _deviceInfo['model'].toString().isNotEmpty
                                ? _deviceInfo['model'].toString()
                                : 'Disque de stockage',
                            style: theme.textTheme.titleLarge?.copyWith(fontWeight: FontWeight.bold),
                          ),
                          const SizedBox(height: 4),
                          Text(
                            'Chemin système : ${_deviceInfo['path']}',
                            style: theme.textTheme.bodyMedium?.copyWith(color: theme.colorScheme.outline),
                          ),
                          const SizedBox(height: 4),
                          Text(
                            'Numéro de série : ${_deviceInfo['serial']}',
                            style: theme.textTheme.bodySmall?.copyWith(color: theme.colorScheme.outline),
                          ),
                        ],
                      ),
                    ),
                    Column(
                      crossAxisAlignment: CrossAxisAlignment.end,
                      children: [
                        Text(
                          sizeFormatted,
                          style: theme.textTheme.headlineMedium?.copyWith(
                            fontWeight: FontWeight.bold,
                            color: theme.colorScheme.primary,
                          ),
                        ),
                        const SizedBox(height: 4),
                        Chip(
                          label: Text('${_deviceInfo['sectorSize']} Bytes/Secteur'),
                          visualDensity: VisualDensity.compact,
                        ),
                      ],
                    ),
                  ],
                ),
              ),
            ),

            const SizedBox(height: 24),

            // Barre d'actions principales
            Row(
              children: [
                Expanded(
                  child: OutlinedButton.icon(
                    style: OutlinedButton.styleFrom(
                      padding: const EdgeInsets.symmetric(vertical: 16),
                    ),
                    onPressed: () {
                      Navigator.of(context).push(
                        MaterialPageRoute(
                          builder: (context) => SmartInspectorScreen(device: _deviceInfo),
                        ),
                      );
                    },
                    icon: const Icon(Icons.health_and_safety_rounded, color: Colors.teal),
                    label: const Text('Inspecter la santé S.M.A.R.T.'),
                  ),
                ),
                const SizedBox(width: 16),
                Expanded(
                  child: FilledButton.icon(
                    style: FilledButton.styleFrom(
                      backgroundColor: Colors.redAccent,
                      padding: const EdgeInsets.symmetric(vertical: 16),
                    ),
                    onPressed: () {
                      Navigator.of(context).push(
                        MaterialPageRoute(
                          builder: (context) => FormatWizardScreen(device: _deviceInfo),
                        ),
                      );
                    },
                    icon: const Icon(Icons.cleaning_services_rounded),
                    label: const Text('Effacement Sécurisé'),
                  ),
                ),
              ],
            ),

            const SizedBox(height: 32),

            // Section de la table des partitions
            Text(
              'Partitions & Volumes Détectés',
              style: theme.textTheme.titleMedium?.copyWith(fontWeight: FontWeight.bold),
            ),
            const SizedBox(height: 12),

            if (_isLoadingPartitions)
              const Padding(
                padding: EdgeInsets.all(32),
                child: Center(
                  child: CircularProgressIndicator(),
                ),
              )
            else if (_partitions.isEmpty)
              Card(
                color: theme.colorScheme.surfaceContainerHighest.withAlpha(76),
                child: Padding(
                  padding: const EdgeInsets.all(32.0),
                  child: Center(
                    child: Column(
                      children: [
                        Icon(Icons.space_bar_rounded, size: 48, color: theme.colorScheme.outline),
                        const SizedBox(height: 12),
                        Text(
                          'Aucune partition détectée sur ce périphérique.',
                          style: theme.textTheme.bodyLarge?.copyWith(color: theme.colorScheme.outline),
                        ),
                        const SizedBox(height: 4),
                        const Text('Le disque est peut-être non initialisé ou totalement vierge.'),
                      ],
                    ),
                  ),
                ),
              )
            else
              ListView.builder(
                shrinkWrap: true,
                physics: const NeverScrollableScrollPhysics(),
                itemCount: _partitions.length,
                itemBuilder: (context, index) {
                  final part = _partitions[index];
                  final partSize = _formatBytes((part['sizeInBytes'] as num).toInt());

                  return Card(
                    margin: const EdgeInsets.only(bottom: 8),
                    child: ListTile(
                      leading: CircleAvatar(
                        backgroundColor: theme.colorScheme.secondaryContainer,
                        child: Text('${index + 1}'),
                      ),
                      title: Text(
                        part['label'].toString().isNotEmpty
                            ? part['label'].toString()
                            : 'Partition ${index + 1}',
                        style: const TextStyle(fontWeight: FontWeight.bold),
                      ),
                      subtitle: Text(
                        'Point de montage : ${part['mountPoint'].toString().isEmpty ? "Non monté" : part['mountPoint']} | Système de fichiers : ${part['fileSystem']}',
                      ),
                      trailing: Text(
                        partSize,
                        style: theme.textTheme.titleSmall?.copyWith(fontWeight: FontWeight.w600),
                      ),
                    ),
                  );
                },
              ),
          ],
        ),
      ),
    );
  }
}