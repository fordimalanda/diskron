/**
 * @file progress_bar.cpp
 * @brief Terminal Progress Bar & Speed Meter implementation.
 */

#include <iostream>
#include <iomanip>
#include <string>
#include <stdint.h>

namespace diskron::cli::ui {

void render_progress(uint64_t processed, uint64_t total, uint64_t bytes_per_sec) {
    if (total == 0) return;

    constexpr int bar_width = 30;
    double ratio = static_cast<double>(processed) / static_cast<double>(total);
    if (ratio > 1.0) ratio = 1.0;

    int pos = static_cast<int>(bar_width * ratio);
    double speed_mb = static_cast<double>(bytes_per_sec) / (1024.0 * 1024.0);

    std::cout << "\r[";
    for (int i = 0; i < bar_width; ++i) {
        if (i < pos) std::cout << "=";
        else if (i == pos) std::cout << ">";
        else std::cout << " ";
    }

    std::cout << "] " << std::setw(5) << std::fixed << std::setprecision(1) << (ratio * 100.0) << "% "
              << "| Debit: " << std::setw(7) << std::fixed << std::setprecision(2) << speed_mb << " MB/s"
              << std::flush;

    if (processed >= total) {
        std::cout << std::endl;
    }
}

} // namespace diskron::cli::ui