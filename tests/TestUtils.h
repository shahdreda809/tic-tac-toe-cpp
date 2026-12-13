#ifndef TESTUTILS_H
#define TESTUTILS_H

#include <iostream>
#include <string>

// Minimal test helper: no external library is needed.
static int passed = 0;
static int failed = 0;

// Prints [PASS] or [FAIL] for one check and updates the counters.
static void check(const std::string& name, bool condition) {
    if (condition) {
        passed++;
        std::cout << "[PASS] " << name << "\n";
    } else {
        failed++;
        std::cout << "[FAIL] " << name << "\n";
    }
}

// Prints the totals. Returns 0 when every check passed, 1 otherwise,
// so the result can be used as the program's exit code.
static int summary() {
    std::cout << "\nPassed: " << passed << " | Failed: " << failed << "\n";
    return failed == 0 ? 0 : 1;
}

#endif
