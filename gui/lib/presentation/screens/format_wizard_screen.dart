import 'package:flutter/material.dart';
import 'package:provider/provider.dart';
import '../providers/formatting_process_provider.dart';
import '../widgets/safety_dialog.dart';

class FormatWizardScreen extends StatefulWidget {
  final Map<String, dynamic> device;

  const FormatWizardScreen({super.key, required this.device});

  @override
  State<FormatWizardScreen> createState() => _FormatWizardScreenState();
}

class _FormatWizardScreenState extends State<FormatWizardScreen> {
  int _selectedMethodIndex = 0;

  final List<Map<String, String>> _methods = [
    {
      'name': 'Passe Unique (Zero-Fill)',
      'desc': 'Écrit des zéros sur la totalité du disque (1 passe). Rapide et suffisant pour un usage standard.',
    },
    {
      'name': 'DoD 5220.22-M (3 Passes)',
      'desc': 'Norme du département de la défense US. Passes de zéros, uns et caractères aléatoires.',
    },
    {
      'name': 'Algorithme Gutmann (35 Passes)',
      'desc': 'Effacement militaire haute sécurité. Destruction thermique et magnétique des résidus de données.',
    },
  ];

  void _showSafetyConfirmation(BuildContext context) {
    showDialog(
      context: context,
      barrierDismissible: false,
      builder: (ctx) => SafetyDialog(
        deviceName: widget.device['model'].toString().isNotEmpty
            ? widget.device['model'].toString()
            : 'Disque Inconnu',
        devicePath: widget.device['path'].toString(),
        selectedMethod: _methods[_selectedMethodIndex]['name']!,
        onConfirmed: () => _executeFormatting(context),
      ),
    );
  }

  Future<void> _executeFormatting(BuildContext context) async {
    final provider = context.read<FormattingProcessProvider>();
    final path = widget.device['path'].toString();

    await provider.startFormat(path, _selectedMethodIndex);
  }

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);

    return Scaffold(
      appBar: AppBar(
        title: const Text('Assistant d\'Effacement Sécurisé'),
      ),
      body: Consumer<FormattingProcessProvider>(
        builder: (context, process, child) {
          if (process.status == FormatStatus.inProgress) {
            return _buildProgressView(theme, process);
          } else if (process.status == FormatStatus.completed) {
            return _buildSuccessView(theme, process);
          } else if (process.status == FormatStatus.failed) {
            return _buildFailureView(theme, process);
          }

          return _buildMethodSelectionView(theme);
        },
      ),
    );
  }

  Widget _buildMethodSelectionView(ThemeData theme) {
    return Padding(
      padding: const EdgeInsets.all(24.0),
      child: Column(
        crossAxisAlignment: CrossAxisAlignment.start,
        children: [
          Text(
            'Sélectionnez la méthode d\'effacement',
            style: theme.textTheme.headlineSmall?.copyWith(fontWeight: FontWeight.bold),
          ),
          const SizedBox(height: 8),
          Text(
            'Cible : ${widget.device['model']} (${widget.device['path']})',
            style: theme.textTheme.titleMedium?.copyWith(color: theme.colorScheme.primary),
          ),
          const SizedBox(height: 24),
          Expanded(
            child: ListView.builder(
              itemCount: _methods.length,
              itemBuilder: (context, index) {
                final method = _methods[index];
                final isSelected = _selectedMethodIndex == index;
                return Card(
                  margin: const EdgeInsets.only(bottom: 12),
                  elevation: isSelected ? 3 : 1,
                  shape: RoundedRectangleBorder(
                    borderRadius: BorderRadius.circular(12),
                    side: BorderSide(
                      color: isSelected
                          ? theme.colorScheme.primary
                          : Colors.transparent,
                      width: 2,
                    ),
                  ),
                  child: RadioListTile<int>(
                    value: index,
                    groupValue: _selectedMethodIndex,
                    onChanged: (val) {
                      if (val != null) {
                        setState(() => _selectedMethodIndex = val);
                      }
                    },
                    title: Text(
                      method['name']!,
                      style: const TextStyle(fontWeight: FontWeight.bold),
                    ),
                    subtitle: Padding(
                      padding: const EdgeInsets.only(top: 4.0),
                      child: Text(method['desc']!),
                    ),
                    selected: isSelected,
                    activeColor: theme.colorScheme.primary,
                  ),
                );
              },
            ),
          ),
          Row(
            mainAxisAlignment: MainAxisAlignment.end,
            children: [
              OutlinedButton(
                onPressed: () => Navigator.of(context).pop(),
                child: const Text('Annuler'),
              ),
              const SizedBox(width: 12),
              FilledButton.icon(
                style: FilledButton.styleFrom(backgroundColor: Colors.redAccent),
                onPressed: () => _showSafetyConfirmation(context),
                icon: const Icon(Icons.shield_outlined),
                label: const Text('Continuer'),
              ),
            ],
          ),
        ],
      ),
    );
  }

  Widget _buildProgressView(ThemeData theme, FormattingProcessProvider process) {
    final speedMb = (process.bytesPerSec / (1024 * 1024)).toStringAsFixed(1);

    return Padding(
      padding: const EdgeInsets.all(32.0),
      child: Center(
        child: Column(
          mainAxisAlignment: MainAxisAlignment.center,
          children: [
            SizedBox(
              width: 120,
              height: 120,
              child: CircularProgressIndicator(
                value: process.progressPercentage / 100,
                strokeWidth: 10,
              ),
            ),
            const SizedBox(height: 32),
            Text(
              '${process.progressPercentage.toStringAsFixed(1)} %',
              style: theme.textTheme.displaySmall?.copyWith(fontWeight: FontWeight.bold),
            ),
            const SizedBox(height: 12),
            Text(
              'Effacement du périphérique en cours...',
              style: theme.textTheme.titleLarge,
            ),
            const SizedBox(height: 8),
            Text(
              'Vitesse moyenne : $speedMb Mo/s',
              style: theme.textTheme.bodyLarge?.copyWith(color: theme.colorScheme.outline),
            ),
          ],
        ),
      ),
    );
  }

  Widget _buildSuccessView(ThemeData theme, FormattingProcessProvider process) {
    return Center(
      child: Column(
        mainAxisAlignment: MainAxisAlignment.center,
        children: [
          const Icon(Icons.check_circle_rounded, size: 80, color: Colors.green),
          const SizedBox(height: 16),
          Text(
            'Opération Terminée !',
            style: theme.textTheme.headlineMedium?.copyWith(fontWeight: FontWeight.bold),
          ),
          const SizedBox(height: 8),
          const Text('Le disque a été intégralement effacé avec succès.'),
          const SizedBox(height: 24),
          FilledButton(
            onPressed: () {
              process.reset();
              Navigator.of(context).pop();
            },
            child: const Text('Retour au menu principal'),
          ),
        ],
      ),
    );
  }

  Widget _buildFailureView(ThemeData theme, FormattingProcessProvider process) {
    return Padding(
      padding: const EdgeInsets.all(24.0),
      child: Center(
        child: Column(
          mainAxisAlignment: MainAxisAlignment.center,
          children: [
            const Icon(Icons.error_rounded, size: 80, color: Colors.redAccent),
            const SizedBox(height: 16),
            Text(
              'Échec du formatage',
              style: theme.textTheme.headlineMedium?.copyWith(fontWeight: FontWeight.bold),
            ),
            const SizedBox(height: 8),
            Text(
              process.errorMessage,
              textAlign: TextAlign.center,
              style: theme.textTheme.bodyMedium?.copyWith(color: theme.colorScheme.error),
            ),
            const SizedBox(height: 24),
            FilledButton.icon(
              onPressed: () => process.reset(),
              icon: const Icon(Icons.refresh_rounded),
              label: const Text('Réessayer'),
            ),
          ],
        ),
      ),
    );
  }
}