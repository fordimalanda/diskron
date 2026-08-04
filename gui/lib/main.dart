import 'package:flutter/material.dart';
import 'presentation/screens/home_screen.dart';
import 'presentation/theme/app_theme.dart';

void main() {
  WidgetsFlutterBinding.ensureInitialized();
  runApp(const DiskronApp());
}

class DiskronApp extends StatelessWidget {
  const DiskronApp({super.key});

  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      title: 'DISKRON Suite',
      debugShowCheckedModeBanner: false,
      theme: AppTheme.lightTheme,
      darkTheme: AppTheme.darkTheme,
      themeMode: ThemeMode.system, // S'adapte au système
      home: const HomeScreen(),
    );
  }
}