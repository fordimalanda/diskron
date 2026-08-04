import 'package:flutter/material.dart';
import '../../core/ffi/diskron_bridge.dart';

class SmartInspectorScreen extends StatefulWidget {
  final Map<String, dynamic> device;

  const SmartInspectorScreen({super.key, required this.device});

  @override
  State<SmartInspectorScreen> createState() => _SmartInspectorScreenState();
}

class _SmartInspectorScreenState extends State<SmartInspectorScreen> {
  bool _isLoading = true;
  Map<String, dynamic>? _smartData;

  @override
  void initState() {
    super.initState();
    _fetchSmartData();
  }

  Future<void> _fetchSmartData() async {
    setState(() => _isLoading = true);

    final path = widget.device['path'].toString();
    final data = DiskronBridge.instance.getSmartAttributes(path);

    setState(() {
      _smartData = data;
      _isLoading = false;
    });
  }

  Color _getHealthColor(String status) {
    switch (status.toUpperCase()) {
      case 'GOOD':
      case 'PASSED':
      case 'BON':
        return Colors.green;
      case 'WARNING':
      case 'ATTENTION':
        return Colors.orange;
      case 'BAD':
      case 'CRITICAL':
      case 'ECHEC':
        return Colors.red;
      default:
        return Colors.grey;
    }
  }

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);

    return Scaffold(
      appBar: AppBar(
        title: const Text('Diagnostic S.M.A.R.T.'),
        actions: [
          IconButton(
            icon: const Icon(Icons.refresh_rounded),
            tooltip: 'Recharger la télémétrie',
            onPressed: _fetchSmartData,
          ),
        ],
      ),
      body: _isLoading
          ? const Center(child: CircularProgressIndicator())
          : _smartData == null || (_smartData!['attributes'] as List? ?? []).isEmpty
              ? _buildNoSmartView(theme)
              : _buildSmartDetails(theme),
    );
  }

  Widget _buildNoSmartView(ThemeData theme) {
    return Center(
      child: Padding(
        padding: const EdgeInsets.all(32.0),
        child: Column(
          mainAxisAlignment: MainAxisAlignment.center,
          children: [
            Icon(Icons.shield_moon_outlined, size: 64, color: theme.colorScheme.outline),
            const SizedBox(height: 16),
            Text(
              'S.M.A.R.T. indisponible',
              style: theme.textTheme.headlineSmall?.copyWith(fontWeight: FontWeight.bold),
            ),
            const SizedBox(height: 8),
            Text(
              'Impossible de lire les attributs de télémétrie pour le disque ${widget.device['path']}.\nLe contrôleur USB/SATA ne supporte pas le passthrough NVMe/ATA ou les droits root/admin sont incomplets.',
              textAlign: TextAlign.center,
              style: theme.textTheme.bodyMedium?.copyWith(color: theme.colorScheme.outline),
            ),
            const SizedBox(height: 24),
            FilledButton.icon(
              onPressed: _fetchSmartData,
              icon: const Icon(Icons.replay_rounded),
              label: const Text('Réessayer'),
            ),
          ],
        ),
      ),
    );
  }

  Widget _buildSmartDetails(ThemeData theme) {
    final status = _smartData!['overallStatus']?.toString() ?? 'PASSED';
    final temp = _smartData!['temperature']?.toString() ?? 'N/A';
    final attributes = List<Map<String, dynamic>>.from(_smartData!['attributes'] as List);
    final healthColor = _getHealthColor(status);

    return SingleChildScrollView(
      padding: const EdgeInsets.all(24.0),
      child: Column(
        crossAxisAlignment: CrossAxisAlignment.start,
        children: [
          // Carte résumé de la santé du disque
          Card(
            elevation: 2,
            child: Padding(
              padding: const EdgeInsets.all(20.0),
              child: Row(
                children: [
                  Container(
                    padding: const EdgeInsets.all(16),
                    decoration: BoxDecoration(
                      color: healthColor.withOpacity(0.15),
                      shape: BoxShape.circle,
                    ),
                    child: Icon(
                      status.toUpperCase() == 'PASSED' || status.toUpperCase() == 'GOOD'
                          ? Icons.check_circle_rounded
                          : Icons.warning_rounded,
                      size: 40,
                      color: healthColor,
                    ),
                  ),
                  const SizedBox(width: 20),
                  Expanded(
                    child: Column(
                      crossAxisAlignment: CrossAxisAlignment.start,
                      children: [
                        Text(
                          'État du disque : ${status.toUpperCase()}',
                          style: theme.textTheme.titleLarge?.copyWith(
                            fontWeight: FontWeight.bold,
                            color: healthColor,
                          ),
                        ),
                        const SizedBox(height: 4),
                        Text(
                          'Périphérique : ${widget.device['model']} (${widget.device['path']})',
                          style: theme.textTheme.bodyMedium,
                        ),
                      ],
                    ),
                  ),
                  Column(
                    crossAxisAlignment: CrossAxisAlignment.end,
                    children: [
                      Row(
                        children: [
                          const Icon(Icons.thermostat_rounded, color: Colors.deepOrange),
                          const SizedBox(width: 4),
                          Text(
                            '$temp °C',
                            style: theme.textTheme.headlineSmall?.copyWith(
                              fontWeight: FontWeight.bold,
                            ),
                          ),
                        ],
                      ),
                      const SizedBox(height: 4),
                      Text(
                        'Température',
                        style: theme.textTheme.bodySmall?.copyWith(color: theme.colorScheme.outline),
                      ),
                    ],
                  ),
                ],
              ),
            ),
          ),

          const SizedBox(height: 28),

          Text(
            'Attributs de Télémétrie Matérielle',
            style: theme.textTheme.titleMedium?.copyWith(fontWeight: FontWeight.bold),
          ),
          const SizedBox(height: 12),

          // Tableau détaillé des attributs S.M.A.R.T.
          Card(
            clipBehavior: Clip.antiAlias,
            elevation: 1,
            child: DataTable(
              columnSpacing: 24,
              columns: const [
                DataColumn(label: Text('ID', style: TextStyle(fontWeight: FontWeight.bold))),
                DataColumn(label: Text('Attribut', style: TextStyle(fontWeight: FontWeight.bold))),
                DataColumn(label: Text('Valeur', style: TextStyle(fontWeight: FontWeight.bold))),
                DataColumn(label: Text('Pire', style: TextStyle(fontWeight: FontWeight.bold))),
                DataColumn(label: Text('Seuil', style: TextStyle(fontWeight: FontWeight.bold))),
                DataColumn(label: Text('Brut (Raw)', style: TextStyle(fontWeight: FontWeight.bold))),
              ],
              rows: attributes.map((attr) {
                final isFailing = (attr['value'] as num? ?? 100) <= (attr['threshold'] as num? ?? 0);
                return DataRow(
                  color: MaterialStateProperty.resolveWith<Color?>(
                    (states) => isFailing ? Colors.red.withOpacity(0.1) : null,
                  ),
                  cells: [
                    DataCell(Text('0x${(attr['id'] as int).toRadixString(16).padLeft(2, '0').toUpperCase()}')),
                    DataCell(
                      Text(
                        attr['name'].toString(),
                        style: const TextStyle(fontWeight: FontWeight.w600),
                      ),
                    ),
                    DataCell(Text(attr['value'].toString())),
                    DataCell(Text(attr['worst'].toString())),
                    DataCell(Text(attr['threshold'].toString())),
                    DataCell(Text(attr['rawValue'].toString())),
                  ],
                );
              }).toList(),
            ),
          ),
        ],
      ),
    );
  }
}