import 'package:flutter_test/flutter_test.dart';
import 'package:diskron_gui/main.dart';

void main() {
  testWidgets('App initializes successfully', (WidgetTester tester) async {
    await tester.pumpWidget(const DiskronApp());
    expect(find.byType(DiskronApp), findsOneWidget);
  });
}
