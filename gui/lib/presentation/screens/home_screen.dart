import 'package:flutter/material.dart';
import '../../core/ffi/diskron_bridge.dart';
import 'disk_detail_screen.dart';

class HomeScreen extends StatefulWidget {
  const HomeScreen({super.key});

  @override
  State<HomeScreen> createState() => _HomeScreenState();
}

class _HomeScreenState extends State<HomeScreen> {
  List<Map<String, dynamic>> _devices = [];
  bool _isLoading = true;
  bool _engineInitialized = false;
  String _errorDetail = '';

  @override
  void initState() {
    super.initState();
    _initializeAndScan();
  }

  Future<void> _initializeAndScan() async {
    setState(() {
      _isLoading = true;
      _errorDetail = '';
    });

    final bridge = DiskronBridge.instance;

    // Vérification : la DLL/SO a-t-elle pu être chargée ?
    if (!bridge.isAvailable) {
      setState(() {
        _engineInitialized = false;
        _isLoading = false;
        _errorDetail = bridge.loadError;
      });
      return;
    }

    final ok = bridge.initEngine();
    if (ok) {
      final list = bridge.getStorageDevices();
      setState(() {
        _engineInitialized = true;
        _devices = list;
        _isLoading = false;
      });
    } else {
      setState(() {
        _engineInitialized = false;
        _isLoading = false;
        _errorDetail = 'Privilèges insuffisants. Relancez en tant qu\'Administrateur.';
      });
    }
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

  String _getBusTypeName(int busType) {
    switch (busType) {
      case 1:
        return 'NVMe';
      case 2:
        return 'SATA';
      case 3:
        return 'USB';
      case 4:
        return 'SCSI';
      case 5:
        return 'SD Card';
      default:
        return 'Unknown Bus';
    }
  }

  IconData _getBusIcon(int busType) {
    switch (busType) {
      case 1:
        return Icons.flash_on_rounded; // NVMe
      case 2:
        return Icons.storage_rounded; // SATA
      case 3:
        return Icons.usb_rounded; // USB
      case 5:
        return Icons.sd_card_rounded; // SD Card
      default:
        return Icons.storage_rounded;
    }
  }

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);

    return Scaffold(
      appBar: AppBar(
        title: const Row(
          children: [
            Icon(Icons.disc_full_rounded, color: Colors.indigoAccent),
            SizedBox(width: 12),
            Text(
              'DISKRON Suite',
              style: TextStyle(fontWeight: FontWeight.bold, letterSpacing: 0.8),
            ),
          ],
        ),
        actions: [
          IconButton(
            icon: const Icon(Icons.refresh_rounded),
            tooltip: 'Actualiser les disques',
            onPressed: _initializeAndScan,
          ),
          const SizedBox(width: 8),
        ],
      ),
      body: _isLoading
          ? const Center(child: CircularProgressIndicator())
          : !_engineInitialized
              ? _buildAccessDeniedWidget(theme)
              : _devices.isEmpty
                  ? _buildEmptyState(theme)
                  : _buildDeviceList(theme),
    );
  }

  Widget _buildAccessDeniedWidget(ThemeData theme) {
    final isDllError = _errorDetail.toLowerCase().contains('diskron_core') ||
        _errorDetail.toLowerCase().contains('cannot find') ||
        _errorDetail.toLowerCase().contains('introuvable') ||
        _errorDetail.toLowerCase().contains('not found');

    return Center(
      child: Card(
        margin: const EdgeInsets.all(32),
        child: Padding(
          padding: const EdgeInsets.all(24),
          child: Column(
            mainAxisSize: MainAxisSize.min,
            children: [
              Icon(
                isDllError ? Icons.extension_off_rounded : Icons.security_rounded,
                size: 64,
                color: Colors.redAccent,
              ),
              const SizedBox(height: 16),
              Text(
                isDllError ? 'Moteur Natif Introuvable' : 'Privilèges Insuffisants',
                style: theme.textTheme.headlineSmall?.copyWith(fontWeight: FontWeight.bold),
              ),
              const SizedBox(height: 8),
              Text(
                isDllError
                    ? 'diskron_core.dll est introuvable à côté de l\'exécutable.\n'
                      'Assurez-vous que le moteur C++ a été compilé et copié dans le dossier de l\'application.'
                    : 'DISKRON nécessite des droits Administrateur pour accéder aux blocs matériels.',
                textAlign: TextAlign.center,
              ),
              if (_errorDetail.isNotEmpty) ...[
                const SizedBox(height: 12),
                Container(
                  padding: const EdgeInsets.all(10),
                  decoration: BoxDecoration(
                    color: theme.colorScheme.errorContainer.withValues(alpha: 0.4),
                    borderRadius: BorderRadius.circular(8),
                  ),
                  child: Text(
                    _errorDetail,
                    style: theme.textTheme.bodySmall?.copyWith(
                      fontFamily: 'monospace',
                      color: theme.colorScheme.onErrorContainer,
                    ),
                    textAlign: TextAlign.left,
                  ),
                ),
              ],
              const SizedBox(height: 20),
              FilledButton.icon(
                onPressed: _initializeAndScan,
                icon: const Icon(Icons.replay_rounded),
                label: const Text('Réessayer'),
              ),
            ],
          ),
        ),
      ),
    );
  }


  Widget _buildEmptyState(ThemeData theme) {
    return Center(
      child: Column(
        mainAxisAlignment: MainAxisAlignment.center,
        children: [
          Icon(Icons.search_off_rounded, size: 64, color: theme.colorScheme.outline),
          const SizedBox(height: 16),
          Text(
            'Aucun disque physique détecté',
            style: theme.textTheme.titleMedium,
          ),
        ],
      ),
    );
  }

  Widget _buildDeviceList(ThemeData theme) {
    return ListView.builder(
      padding: const EdgeInsets.all(16),
      itemCount: _devices.length,
      itemBuilder: (context, index) {
        final dev = _devices[index];
        final sizeFormatted = _formatBytes(dev['sizeInBytes'] as int);
        final busName = _getBusTypeName(dev['busType'] as int);

        return Card(
          elevation: 2,
          margin: const EdgeInsets.only(bottom: 12),
          child: Padding(
            padding: const EdgeInsets.all(16),
            child: Row(
              children: [
                Container(
                  padding: const EdgeInsets.all(12),
                  decoration: BoxDecoration(
                    color: theme.colorScheme.primaryContainer,
                    borderRadius: BorderRadius.circular(12),
                  ),
                  child: Icon(
                    _getBusIcon(dev['busType'] as int),
                    size: 32,
                    color: theme.colorScheme.onPrimaryContainer,
                  ),
                ),
                const SizedBox(width: 16),
                Expanded(
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      Text(
                        dev['model'].toString().isNotEmpty ? dev['model'].toString() : 'Disque de stockage',
                        style: theme.textTheme.titleMedium?.copyWith(fontWeight: FontWeight.bold),
                      ),
                      const SizedBox(height: 4),
                      Text(
                        'Chemin: ${dev['path']} | Secteur: ${dev['sectorSize']} B | Numéro de série: ${dev['serial']}',
                        style: theme.textTheme.bodySmall?.copyWith(color: theme.colorScheme.outline),
                      ),
                      const SizedBox(height: 8),
                      Row(
                        children: [
                          Chip(
                            label: Text(busName),
                            visualDensity: VisualDensity.compact,
                          ),
                          const SizedBox(width: 8),
                          if (dev['isRemovable'] == true)
                            const Chip(
                              label: Text('Amovible'),
                              avatar: Icon(Icons.eject_rounded, size: 16),
                              visualDensity: VisualDensity.compact,
                            ),
                        ],
                      ),
                    ],
                  ),
                ),
                const SizedBox(width: 16),
                Column(
                  crossAxisAlignment: CrossAxisAlignment.end,
                  children: [
                    Text(
                      sizeFormatted,
                      style: theme.textTheme.headlineSmall?.copyWith(
                        fontWeight: FontWeight.bold,
                        color: theme.colorScheme.primary,
                      ),
                    ),
                    const SizedBox(height: 8),
                    FilledButton.tonalIcon(
                      onPressed: () {
                        Navigator.of(context).push(
                          MaterialPageRoute(
                            builder: (context) => DiskDetailScreen(device: dev),
                          ),
                        );
                      },
                      icon: const Icon(Icons.analytics_rounded),
                      label: const Text('Gérer'),
                    ),
                  ],
                ),
              ],
            ),
          ),
        );
      },
    );
  }
}