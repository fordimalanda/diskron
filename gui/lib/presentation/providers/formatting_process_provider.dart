import 'package:flutter/foundation.dart';
import '../../core/ffi/diskron_bindings.dart';

enum FormatStatus { idle, inProgress, completed, failed }

class FormattingProcessProvider extends ChangeNotifier {
  final DiskronBindings _bindings = DiskronBindings();

  FormatStatus _status = FormatStatus.idle;
  double _progressPercentage = 0.0;
  int _processedBytes = 0;
  int _totalBytes = 0;
  int _bytesPerSec = 0;
  String _errorMessage = '';

  FormatStatus get status => _status;
  double get progressPercentage => _progressPercentage;
  int get processedBytes => _processedBytes;
  int get totalBytes => _totalBytes;
  int get bytesPerSec => _bytesPerSec;
  String get errorMessage => _errorMessage;

  /// Démarre le formatage du disque cible
  Future<bool> startFormat(String devicePath, int methodIndex) async {
    _status = FormatStatus.inProgress;
    _progressPercentage = 0.0;
    _processedBytes = 0;
    _errorMessage = '';
    notifyListeners();

    try {
      final resultCode = await compute(
        _executeFormatNative,
        _FormatArgs(devicePath, methodIndex),
      );

      if (resultCode == 0) {
        _status = FormatStatus.completed;
        _progressPercentage = 100.0;
        notifyListeners();
        return true;
      } else {
        _status = FormatStatus.failed;
        _errorMessage = 'Échec du formatage (Code d\'erreur C++ : $resultCode)';
        notifyListeners();
        return false;
      }
    } catch (e) {
      _status = FormatStatus.failed;
      _errorMessage = 'Exception lors du formatage : ${e.toString()}';
      notifyListeners();
      return false;
    }
  }

  /// Met à jour l'état de progression depuis le callback C++
  void updateProgress(int processed, int total, int speed) {
    _processedBytes = processed;
    _totalBytes = total;
    _bytesPerSec = speed;
    _progressPercentage = total > 0 ? (processed / total) * 100 : 0.0;
    notifyListeners();
  }

  /// Reinitialise l'état du provider
  void reset() {
    _status = FormatStatus.idle;
    _progressPercentage = 0.0;
    _processedBytes = 0;
    _totalBytes = 0;
    _bytesPerSec = 0;
    _errorMessage = '';
    notifyListeners();
  }

  static int _executeFormatNative(_FormatArgs args) {
    final bindings = DiskronBindings();
    return bindings.executeFormatDevice(args.path, args.methodIndex);
  }
}

class _FormatArgs {
  final String path;
  final int methodIndex;
  _FormatArgs(this.path, this.methodIndex);
}