#pragma once
// Tiny test helper: CHECK(cond) prints the failing line and counts it.
// Each test file ends with: return report("name");
#include <cstdio>

static int failures = 0;

#define CHECK(cond) do { \
    if (!(cond)) { printf("  FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); failures++; } \
} while (0)

static int report(const char *name) {
    printf("%-8s %s\n", name, failures ? "FAILED" : "ok");
    return failures ? 1 : 0;
}
