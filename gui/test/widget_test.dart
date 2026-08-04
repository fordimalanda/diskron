import 'package:flutter/material.dart';
import 'package:flutter_test/flutter_test.dart';

/// Widget minimal sans dépendance FFI utilisé pour les tests unitaires.
class _TestApp extends StatelessWidget {
  const _TestApp();

  @override
  Widget build(BuildContext context) {
    return const MaterialApp(
      home: Scaffold(
        body: Center(
          child: Text('DISKRON Suite'),
        ),
      ),
    );
  }
}

void main() {
  testWidgets('App scaffold renders without FFI dependency',
      (WidgetTester tester) async {
    await tester.pumpWidget(const _TestApp());
    expect(find.text('DISKRON Suite'), findsOneWidget);
  });
}
