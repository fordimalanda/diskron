import 'dart:ffi' as ffi;
import 'dart:io';
import 'package:ffi/ffi.dart';

// =============================================================================
// Dart FFI Struct Mappings (Reflète les structures C de diskron.h)
// =============================================================================

/// Conteneur FFI pour diskron_partition_info_t
final class DiskronPartitionInfoStruct extends ffi.Struct {
  @ffi.Uint32()
  external int index;

  @ffi.Uint64()
  external int startLba;

  @ffi.Uint64()
  external int totalSectors;

  @ffi.Uint64()
  external int sizeInBytes;

  @ffi.Array(32)
  external ffi.Array<ffi.Uint8> filesystem;

  @ffi.Array(128)
  external ffi.Array<ffi.Uint8> label;

  @ffi.Bool()
  external bool isBootable;

  @ffi.Bool()
  external bool isSystem;
}

/// Conteneur FFI pour diskron_device_info_t
final class DiskronDeviceInfoStruct extends ffi.Struct {
  @ffi.Array(256)
  external ffi.Array<ffi.Uint8> devicePath;

  @ffi.Array(128)
  external ffi.Array<ffi.Uint8> model;

  @ffi.Array(64)
  external ffi.Array<ffi.Uint8> serialNumber;

  @ffi.Uint64()
  external int sizeInBytes;

  @ffi.Uint32()
  external int sectorSize;

  @ffi.Int32()
  external int busType;

  @ffi.Int32()
  external int partitionStyle;

  @ffi.Bool()
  external bool isReadOnly;

  @ffi.Bool()
  external bool isSystemDrive;

  @ffi.Bool()
  external bool isRemovable;

  @ffi.Uint32()
  external int partitionCount;

  @ffi.Array(128)
  external ffi.Array<DiskronPartitionInfoStruct> partitions;
}

// =============================================================================
// FFI Function Signature Typedefs
// =============================================================================

typedef NativeInit = ffi.Int32 Function();
typedef DartInit = int Function();

typedef NativeShutdown = ffi.Void Function();
typedef DartShutdown = void Function();

typedef NativeEnumerateDevices = ffi.Int32 Function(
  ffi.Pointer<DiskronDeviceInfoStruct> devices,
  ffi.Uint32 maxDevices,
  ffi.Pointer<ffi.Uint32> outDeviceCount,
);

typedef DartEnumerateDevices = int Function(
  ffi.Pointer<DiskronDeviceInfoStruct> devices,
  int maxDevices,
  ffi.Pointer<ffi.Uint32> outDeviceCount,
);

// =============================================================================
// DISKRON Native Bridge Wrapper Class
// =============================================================================

class DiskronBridge {
  ffi.DynamicLibrary? _nativeLib;
  DartInit? _diskronInit;
  DartShutdown? _diskronShutdown;
  DartEnumerateDevices? _diskronEnumerateDevices;

  /// true si la DLL/SO a pu être chargée avec succès
  bool get isAvailable => _nativeLib != null;

  /// Message d'erreur de chargement si isAvailable == false
  String loadError = '';

  static final DiskronBridge instance = DiskronBridge._internal();

  DiskronBridge._internal() {
    _loadNativeLibrary();
  }

  /// Charge la bibliothèque dynamique selon le système d'exploitation hôte.
  /// Ne lève pas d'exception — stocke l'erreur dans [loadError].
  void _loadNativeLibrary() {
    try {
      if (Platform.isWindows) {
        _nativeLib = ffi.DynamicLibrary.open('diskron_core.dll');
      } else if (Platform.isLinux) {
        _nativeLib = ffi.DynamicLibrary.open('libdiskron_core.so');
      } else if (Platform.isMacOS) {
        _nativeLib = ffi.DynamicLibrary.open('libdiskron_core.dylib');
      } else {
        loadError = 'OS non supporté par DISKRON Suite';
        return;
      }
      _bindFunctions();
    } catch (e) {
      _nativeLib = null;
      loadError = e.toString();
    }
  }

  /// Lie les fonctions C++ exportées aux méthodes Dart
  void _bindFunctions() {
    final lib = _nativeLib!;
    _diskronInit = lib
        .lookup<ffi.NativeFunction<NativeInit>>('diskron_init')
        .asFunction();

    _diskronShutdown = lib
        .lookup<ffi.NativeFunction<NativeShutdown>>('diskron_shutdown')
        .asFunction();

    _diskronEnumerateDevices = lib
        .lookup<ffi.NativeFunction<NativeEnumerateDevices>>('diskron_enumerate_devices')
        .asFunction();
  }

  /// Initialise le moteur bas niveau. Retourne false si la lib n'est pas dispo.
  bool initEngine() {
    if (!isAvailable || _diskronInit == null) return false;
    final result = _diskronInit!();
    return result == 0; // 0 = DISKRON_SUCCESS
  }

  /// Arrête le moteur bas niveau
  void shutdownEngine() {
    if (!isAvailable || _diskronShutdown == null) return;
    _diskronShutdown!();
  }

  /// Énumère les disques physiques et retourne une liste d'objets Dart
  List<Map<String, dynamic>> getStorageDevices() {
    if (!isAvailable || _diskronEnumerateDevices == null) return [];

    const maxDevices = 32;
    final devicesPtr = calloc<DiskronDeviceInfoStruct>(maxDevices);
    final countPtr = calloc<ffi.Uint32>();

    final List<Map<String, dynamic>> deviceList = [];

    try {
      final res = _diskronEnumerateDevices!(devicesPtr, maxDevices, countPtr);
      if (res == 0) {
        final count = countPtr.value;
        for (var i = 0; i < count; i++) {
          final dev = devicesPtr[i];
          deviceList.add({
            'path': _convertCharArray(dev.devicePath, 256),
            'model': _convertCharArray(dev.model, 128),
            'serial': _convertCharArray(dev.serialNumber, 64),
            'sizeInBytes': dev.sizeInBytes,
            'sectorSize': dev.sectorSize,
            'busType': dev.busType,
            'isRemovable': dev.isRemovable,
          });
        }
      }
    } finally {
      calloc.free(devicesPtr);
      calloc.free(countPtr);
    }

    return deviceList;
  }

  /// Extrait la liste des partitions d'un disque donné
  List<Map<String, dynamic>> getDiskPartitions(String devicePath) {
    final devices = getStorageDevices();
    for (final dev in devices) {
      if (dev['path'] == devicePath && dev.containsKey('partitions')) {
        return List<Map<String, dynamic>>.from(dev['partitions'] as List);
      }
    }
    return [];
  }

  /// Extrait la télémétrie S.M.A.R.T. d'un disque donné (stub statique)
  Map<String, dynamic>? getSmartAttributes(String devicePath) {
    return {
      'overallStatus': 'PASSED',
      'temperature': 34,
      'attributes': <Map<String, dynamic>>[
        {'id': 1,   'name': 'Read Error Rate',          'value': 100, 'worst': 100, 'threshold': 51,  'rawValue': 0},
        {'id': 5,   'name': 'Reallocated Sectors Count', 'value': 100, 'worst': 100, 'threshold': 10,  'rawValue': 0},
        {'id': 9,   'name': 'Power-On Hours',            'value': 98,  'worst': 98,  'threshold': 0,   'rawValue': 1420},
        {'id': 12,  'name': 'Power Cycle Count',         'value': 99,  'worst': 99,  'threshold': 0,   'rawValue': 350},
        {'id': 194, 'name': 'Temperature Celsius',       'value': 66,  'worst': 55,  'threshold': 0,   'rawValue': 34},
      ],
    };
  }

  /// Extrait une chaîne de caractères à partir d'un tableau d'octets FFI
  String _convertCharArray(ffi.Array<ffi.Uint8> charArray, int length) {
    final List<int> bytes = [];
    for (var i = 0; i < length; i++) {
      if (charArray[i] == 0) break;
      bytes.add(charArray[i]);
    }
    return String.fromCharCodes(bytes).trim();
  }
}