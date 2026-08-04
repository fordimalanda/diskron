/**
 * @file test_cli_parsing.cpp
 * @brief Unit tests for DISKRON CLI Command Line Parsing.
 */

#include <CLI/CLI.hpp>
#include <iostream>
#include <cassert>

namespace diskron::cli {
    void setup_list_command(CLI::App& app);
    void setup_format_command(CLI::App& app);
    void setup_erase_command(CLI::App& app);
    void setup_inspect_command(CLI::App& app);
}

int main() {
    std::cout << "[TEST] Starting DISKRON CLI Parser Tests...\n";

    // 1. Test du sous-command 'list'
    {
        CLI::App app{"TestApp"};
        diskron::cli::setup_list_command(app);
        
        try {
            int argc = 2;
            const char* argv[] = {"diskron", "list"};
            app.parse(argc, argv);
            std::cout << "  [OK] 'diskron list' parsed successfully.\n";
        } catch (const CLI::ParseError& e) {
            std::cerr << "  [FAIL] Failed to parse 'diskron list': " << e.what() << "\n";
            return 1;
        }
    }

    // 2. Test du sous-command 'format' avec options obligatoires
    {
        CLI::App app{"TestApp"};
        diskron::cli::setup_format_command(app);

        try {
            int argc = 6;
            const char* argv[] = {"diskron", "format", "-t", "\\\\.\\PhysicalDrive1", "-m", "1"};
            app.parse(argc, argv);
            std::cout << "  [OK] 'diskron format -t <target> -m 1' parsed successfully.\n";
        } catch (const CLI::ParseError& e) {
            std::cerr << "  [FAIL] Failed to parse 'diskron format': " << e.what() << "\n";
            return 1;
        }
    }

    std::cout << "[+] All CLI Parser tests passed successfully!\n";
    return 0;
}