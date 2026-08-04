import 'package:flutter/material.dart';

class SafetyDialog extends StatefulWidget {
  final String deviceName;
  final String devicePath;
  final String selectedMethod;
  final VoidCallback onConfirmed;

  const SafetyDialog({
    super.key,
    required this.deviceName,
    required this.devicePath,
    required this.selectedMethod,
    required this.onConfirmed,
  });

  @override
  State<SafetyDialog> createState() => _SafetyDialogState();
}

class _SafetyDialogState extends State<SafetyDialog> {
  final TextEditingController _confirmController = TextEditingController();
  bool _isMatch = false;

  static const String _requiredWord = 'EFFACER';

  @override
  void dispose() {
    _confirmController.dispose();
    super.dispose();
  }

  void _validateInput(String value) {
    setState(() {
      _isMatch = value.trim().toUpperCase() == _requiredWord;
    });
  }

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);

    return AlertDialog(
      icon: const Icon(Icons.warning_amber_rounded, size: 48, color: Colors.redAccent),
      title: const Text(
        'Confirmation d\'Effacement Irréversible',
        style: TextStyle(fontWeight: FontWeight.bold),
      ),
      content: SizedBox(
        width: 480,
        child: Column(
          mainAxisSize: MainAxisSize.min,
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            Container(
              padding: const EdgeInsets.all(12),
              decoration: BoxDecoration(
                color: theme.colorScheme.errorContainer.withOpacity(0.4),
                borderRadius: BorderRadius.circular(8),
                border: Border.all(color: theme.colorScheme.error),
              ),
              child: Text(
                'ATTENTION : Toutes les données présentes sur le périphérique (${widget.devicePath}) seront détruites de façon définitive via la méthode "$widget.selectedMethod".',
                style: theme.textTheme.bodyMedium?.copyWith(
                  color: theme.colorScheme.onErrorContainer,
                  fontWeight: FontWeight.w600,
                ),
              ),
            ),
            const SizedBox(height: 16),
            Text(
              'Disque cible : ${widget.deviceName}',
              style: theme.textTheme.titleSmall?.copyWith(fontWeight: FontWeight.bold),
            ),
            const SizedBox(height: 16),
            Text(
              'Pour confirmer l\'opération, saisissez "$_requiredWord" ci-dessous :',
              style: theme.textTheme.bodyMedium,
            ),
            const SizedBox(height: 8),
            TextField(
              controller: _confirmController,
              onChanged: _validateInput,
              autofocus: true,
              decoration: InputDecoration(
                border: const OutlineInputBorder(),
                hintText: _requiredWord,
                errorText: _confirmController.text.isNotEmpty && !_isMatch
                    ? 'Le mot de confirmation ne correspond pas'
                    : null,
              ),
            ),
          ],
        ),
      ),
      actions: [
        TextButton(
          onPressed: () => Navigator.of(context).pop(),
          child: const Text('Annuler'),
        ),
        FilledButton.icon(
          style: FilledButton.styleFrom(
            backgroundColor: Colors.red,
            foregroundColor: Colors.white,
          ),
          onPressed: _isMatch
              ? () {
                  Navigator.of(context).pop();
                  widget.onConfirmed();
                }
              : null,
          icon: const Icon(Icons.delete_forever_rounded),
          label: const Text('Lancer l\'effacement'),
        ),
      ],
    );
  }
}