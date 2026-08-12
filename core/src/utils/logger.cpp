/**
 * @file logger.cpp
 * @brief Thread-safe Logging Engine for DISKRON Core Operations.
 * @copyright (c) 2026 DISKRON Suite. All rights reserved.
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <mutex>
#include <chrono>
#include <iomanip>
#include <ctime>
#include <string_view>

#include "diskron/types.h"
#include "diskron/errors.h"

namespace diskron::core::utils {

enum class LogLevel {
    Debug,
    Info,
    Warning,
    Error,
    Critical
};

class Logger {
public:
    static Logger& instance() {
        static Logger instance;
        return instance;
    }

    void set_log_file(const std::string& filepath) {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_file_stream.is_open()) {
            m_file_stream.close();
        }
        m_file_stream.open(filepath, std::ios::out | std::ios::app);
    }

    void log(LogLevel level, std::string_view message) {
        std::lock_guard<std::mutex> lock(m_mutex);

        auto now = std::chrono::system_clock::now();
        auto in_time_t = std::chrono::system_clock::to_time_t(now);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()) % 1000;

        std::tm tm_buf{};
#if defined(_WIN32) || defined(_WIN64)
        localtime_s(&tm_buf, &in_time_t);
#else
        localtime_r(&in_time_t, &tm_buf);
#endif

        const char* level_str = level_to_string(level);

        // Sortie formatée : [2026-08-04 00:40:12.123] [INFO] Message...
        std::ostringstream formatted;
        formatted << "[" << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S")
                  << '.' << std::setfill('0') << std::setw(3) << ms.count() << "] "
                  << "[" << level_str << "] "
                  << message << "\n";

        std::string str = formatted.str();

        // Écriture sur la sortie standard/erreur
        if (level == LogLevel::Error || level == LogLevel::Critical) {
            std::cerr << str;
        } else {
            std::cout << str;
        }

        // Écriture dans le fichier si ouvert
        if (m_file_stream.is_open()) {
            m_file_stream << str;
            m_file_stream.flush();
        }
    }

private:
    Logger() = default;
    ~Logger() {
        if (m_file_stream.is_open()) {
            m_file_stream.close();
        }
    }

    static const char* level_to_string(LogLevel level) noexcept {
        switch (level) {
            case LogLevel::Debug:    return "DEBUG";
            case LogLevel::Info:     return "INFO";
            case LogLevel::Warning:  return "WARN";
            case LogLevel::Error:    return "ERROR";
            case LogLevel::Critical: return "CRIT";
            default:                 return "UNK";
        }
    }

    std::mutex m_mutex;
    std::ofstream m_file_stream;
};

void log_info(std::string_view msg) {
    Logger::instance().log(LogLevel::Info, msg);
}

void log_error(std::string_view msg) {
    Logger::instance().log(LogLevel::Error, msg);
}

void log_warning(std::string_view msg) {
    Logger::instance().log(LogLevel::Warning, msg);
}

} // namespace diskron::core::utils