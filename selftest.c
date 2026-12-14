// Self test for the TESTY_REPORT report file and exit codes.
// Run by check_report.py in CI; it fails on purpose, so it is not a CTest test.
#include <stdlib.h>
#include <string.h>
#include "test.h"

// Simulates code under test that prints in the middle of a test case.
static int noisy(int value)
{
    printf("debug output from code under test\n");
    return value;
}

void test_main(int argc, char *argv[])
{
    const char *mode = argc > 1 ? argv[1] : "";

    if (strcmp(mode, "many") == 0)
    {
        MODULE("Many failures");
        SUITE("Overflow");
        for (int i = 0; i < 300; i++)
            TESTEX("always fails", 0);
        return;
    }

    if (strcmp(mode, "exit") == 0)
    {
        MODULE("Early exit");
        SUITE("Exit");
        TESTEX("before exit", 1);
        exit(3);    // like code under test calling exit(): no end record
    }

    MODULE("Self test");
    SUITE("Mixed \"quoted\"\tsuite");
    TESTEX("passes", noisy(1));
    TESTEX("fails", noisy(0));
    SKIP_TEST(not_run());
    TEST(1 + 1 == 2);
}
