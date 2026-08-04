import 'dart:ffi' as ffi;
import 'dart:io';
import 'package:ffi/ffi.dart';

/// Classe utilitaire chargée de localiser et charger la bibliothèque native DISKRON core.
class NativeLibrary {
  static ffi.DynamicLibrary? _library;

  /// Nom des bibliothèques dynamiques selon la plateforme.
  static const String _windowsLib = 'diskron_core.dll';
  static const String _linuxLib = 'libdiskron_core.so';
  static const String _macOSLib = 'libdiskron_core.dylib';

  /// Accès unique à l'instance de [ffi.DynamicLibrary].
  static ffi.DynamicLibrary get library {
    _library ??= _loadDynamicLibrary();
    return _library!;
  }

  /// Charge dynamiquement la DLL / shared object appropriée selon le système d'exploitation.
  static ffi.DynamicLibrary _loadDynamicLibrary() {
    try {
      if (Platform.isWindows) {
        return ffi.DynamicLibrary.open(_windowsLib);
      } else if (Platform.isLinux) {
        return ffi.DynamicLibrary.open(_linuxLib);
      } else if (Platform.isMacOS) {
        return ffi.DynamicLibrary.open(_macOSLib);
      } else {
        throw UnsupportedError('Système d\'exploitation non pris en charge par DISKRON Suite.');
      }
    } catch (e) {
      throw Exception('Impossible de charger la bibliothèque native DISKRON Core : $e');
    }
  }

  /// Convertit un tableau d'octets natif (terminé par \0) en [String] Dart.
  static String parseCharArray(ffi.Array<ffi.Uint8> array, int maxLength) {
    final List<int> bytes = [];
    for (var i = 0; i < maxLength; i++) {
      final charCode = array[i];
      if (charCode == 0) break; // Terminaison chaîne C '\0'
      bytes.add(charCode);
    }
    return String.fromCharCodes(bytes).trim();
  }

  /// Convertit un pointeur UTF-8 C natif en [String] Dart et libère la mémoire du pointeur.
  static String parseAndFreeUtf8(ffi.Pointer<Utf8> pointer) {
    if (pointer == ffi.Pointer.nullPointer()) return '';
    try {
      return pointer.toDartString();
    } finally {
      calloc.free(pointer);
    }
  }
}