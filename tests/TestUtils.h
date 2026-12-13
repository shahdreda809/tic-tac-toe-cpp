#ifndef TESTUTILS_H
#define TESTUTILS_H

#include <iostream>
#include <string>

static int passed = 0;
static int failed = 0;

static void check(const std::string& name, bool condition) {
    if (condition) {
        passed++;
        std::cout << "[PASS] " << name << "\n";
    } else {
        failed++;
        std::cout << "[FAIL] " << name << "\n";
    }
}

static int summary() {
    std::cout << "\nPassed: " << passed << " | Failed: " << failed << "\n";
    return failed == 0 ? 0 : 1;
}

#endif