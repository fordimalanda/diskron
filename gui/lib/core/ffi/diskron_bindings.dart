// ignore_for_file: camel_case_types, non_constant_identifier_names, library_private_types_in_public_api

import 'dart:ffi' as ffi;
import 'dart:io';
import 'package:ffi/ffi.dart';

// Signatures C pour FFI
typedef _diskron_init_c = ffi.Int32 Function();
typedef _diskron_init_dart = int Function();

typedef _diskron_get_device_count_c = ffi.Int32 Function(ffi.Pointer<ffi.Uint32> out_count);
typedef _diskron_get_device_count_dart = int Function(ffi.Pointer<ffi.Uint32> out_count);

typedef _diskron_format_device_c = ffi.Int32 Function(
  ffi.Pointer<Utf8> device_path,
  ffi.Int32 method,
  ffi.Pointer<ffi.NativeFunction<_ProgressCallbackC>> callback,
  ffi.Pointer<ffi.Void> user_data,
);

typedef _diskron_format_device_dart = int Function(
  ffi.Pointer<Utf8> device_path,
  int method,
  ffi.Pointer<ffi.NativeFunction<_ProgressCallbackC>> callback,
  ffi.Pointer<ffi.Void> user_data,
);

typedef _ProgressCallbackC = ffi.Void Function(
  ffi.Uint64 processed_bytes,
  ffi.Uint64 total_bytes,
  ffi.Uint64 bytes_per_sec,
  ffi.Pointer<ffi.Void> user_data,
);

class DiskronBindings {
  late final ffi.DynamicLibrary _lib;

  // Fonctions natives liées
  late final _diskron_init_dart init;
  late final _diskron_get_device_count_dart getDeviceCount;
  late final _diskron_format_device_dart formatDevice;

  bool _isLoaded = false;

  DiskronBindings() {
    try {
      _lib = _loadLibrary();
      _bindFunctions();
      _isLoaded = true;
    } catch (_) {
      _isLoaded = false;
    }
  }

  /// Charge la bibliothèque partagée native selon la plateforme hôte
  ffi.DynamicLibrary _loadLibrary() {
    if (Platform.isWindows) {
      return ffi.DynamicLibrary.open('diskron_core.dll');
    } else if (Platform.isLinux) {
      return ffi.DynamicLibrary.open('libdiskron_core.so');
    } else if (Platform.isMacOS) {
      return ffi.DynamicLibrary.open('libdiskron_core.dylib');
    }
    throw UnsupportedError('Plateforme non supportée par DISKRON.');
  }

  void _bindFunctions() {
    init = _lib
        .lookup<ffi.NativeFunction<_diskron_init_c>>('diskron_init')
        .asFunction();

    getDeviceCount = _lib
        .lookup<ffi.NativeFunction<_diskron_get_device_count_c>>('diskron_get_device_count')
        .asFunction();

    formatDevice = _lib
        .lookup<ffi.NativeFunction<_diskron_format_device_c>>('diskron_format_device')
        .asFunction();
  }

  /// Récupère le nombre total de disques détectés
  int getStorageDevicesCount() {
    final countPtr = calloc<ffi.Uint32>();
    try {
      final result = getDeviceCount(countPtr);
      if (result == 0) {
        return countPtr.value;
      }
      return 0;
    } finally {
      calloc.free(countPtr);
    }
  }

  /// Exécute l'effacement et le formatage via FFI
  int executeFormatDevice(String path, int methodIndex) {
    if (!_isLoaded) return -1;
    final pathPtr = path.toNativeUtf8();
    try {
      return formatDevice(
        pathPtr,
        methodIndex,
        ffi.Pointer.fromFunction<_ProgressCallbackC>(_onProgressUpdate),
        ffi.nullptr,
      );
    } finally {
      calloc.free(pathPtr);
    }
  }

  /// Callback statique recevant les notifications de progression depuis le C++
  static void _onProgressUpdate(
    int processed,
    int total,
    int speed,
    ffi.Pointer<ffi.Void> userData,
  ) {
    final progress = total > 0 ? (processed / total) * 100 : 0.0;
    assert(progress >= 0);
    // Notification du thread UI Dart possible via Isolate / SendPort
  }
}