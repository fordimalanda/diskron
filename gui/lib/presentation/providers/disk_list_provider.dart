import 'package:flutter/foundation.dart';
import 'package:diskron_gui/core/ffi/diskron_bridge.dart';
import 'package:diskron_gui/core/models/disk_info.dart';

enum DiskListState { initial, loading, loaded, error }

class DiskListProvider extends ChangeNotifier {
  List<DiskInfo> _disks = [];
  DiskListState _state = DiskListState.initial;
  String _errorMessage = '';

  List<DiskInfo> get disks => _disks;
  DiskListState get state => _state;
  String get errorMessage => _errorMessage;
  bool get isLoading => _state == DiskListState.loading;

  /// Lance l'énumération des disques via le pont FFI bas niveau
  Future<void> fetchDisks() async {
    _state = DiskListState.loading;
    _errorMessage = '';
    notifyListeners();

    try {
      // Exécution hors du thread principal UI pour éviter les saccades
      final rawDevices = await compute(_loadDevicesNative, null);
      
      _disks = rawDevices.map((map) => DiskInfo.fromMap(map)).toList();
      _state = DiskListState.loaded;
    } catch (e) {
      _state = DiskListState.error;
      _errorMessage = 'Erreur lors de la détection des disques : ${e.toString()}';
    } finally {
      notifyListeners();
    }
  }

  /// Fonction isolée exécutant les appels FFI
  static List<Map<String, dynamic>> _loadDevicesNative(dynamic _) {
    final bridge = DiskronBridge.instance;
    bridge.initEngine();
    return bridge.getStorageDevices();
  }
}