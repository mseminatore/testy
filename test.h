//--------------------------------------------------------
// Simple CTest CI/CD compatible C/C++ test framework
// 
// Copyright 2022 Mark Seminatore. All rights reserved.
//--------------------------------------------------------
#pragma once

#ifndef __TEST_H
#define __TEST_H

#ifdef __cplusplus
    extern "C" {
#endif

#include <math.h>
#include <stdio.h>
#include <string.h>

#ifndef TESTY_NO_COLOR

// screen control
#define ESC "\x1b"
#define TERM_CLEAR          ESC "[2J" ESC "[H"
#define TERM_BOLD           ESC "[1m"
#define TERM_UNDERLINE      ESC "[4m"
#define TERM_BLINK          ESC "[5m"

// text colors
#define TERM_RESET          ESC "[0m"
#define TERM_BLACK          ESC "[30m"
#define TERM_RED            ESC "[31m"
#define TERM_GREEN          ESC "[32m"
#define TERM_YELLOW         ESC "[33m"
#define TERM_BLUE           ESC "[34m"
#define TERM_MAGENTA        ESC "[35m"
#define TERM_CYAN           ESC "[36m"
#define TERM_WHITE          ESC "[37m"
#define TERM_BRIGHT_BLACK   ESC "[90m"
#define TERM_BRIGHT_RED     ESC "[91m"
#define TERM_BRIGHT_GREEN   ESC "[92m"
#define TERM_BRIGHT_YELLOW  ESC "[93m"
#define TERM_BRIGHT_BLUE    ESC "[94m"
#define TERM_BRIGHT_MAGENTA ESC "[95m"
#define TERM_BRIGHT_CYAN    ESC "[96m"
#define TERM_BRIGHT_WHITE   ESC "[97m"

#ifdef _WIN32
#   define CHECK_MARK TERM_GREEN "\xFB" TERM_RESET
#   define X_MARK TERM_BRIGHT_RED "X" TERM_RESET
#else
#   define CHECK_MARK TERM_GREEN "\u2713" TERM_RESET
#   define X_MARK TERM_BRIGHT_RED "\u274C" TERM_RESET
#endif

#else // TESTY_NO_COLOR

#define TERM_CLEAR          ""
#define TERM_BOLD           ""
#define TERM_UNDERLINE      ""
#define TERM_BLINK          ""
#define TERM_RESET          ""
#define TERM_BLACK          ""
#define TERM_RED            ""
#define TERM_GREEN          ""
#define TERM_YELLOW         ""
#define TERM_BLUE           ""
#define TERM_MAGENTA        ""
#define TERM_CYAN           ""
#define TERM_WHITE          ""
#define TERM_BRIGHT_BLACK   ""
#define TERM_BRIGHT_RED     ""
#define TERM_BRIGHT_GREEN   ""
#define TERM_BRIGHT_YELLOW  ""
#define TERM_BRIGHT_BLUE    ""
#define TERM_BRIGHT_MAGENTA ""
#define TERM_BRIGHT_CYAN    ""
#define TERM_BRIGHT_WHITE   ""
#define CHECK_MARK          "PASS"
#define X_MARK              "FAIL"

#endif // TESTY_NO_COLOR

// Record one test result: prints the PASS/FAIL marker, counts failures, and
// writes a line to the TESTY_REPORT file if one is open. Defined in test_main.c.
void testy_result(int passed, const char *desc, const char *file, int line);
void testy_skip(const char *desc);
void testy_suite(const char *name);
void testy_module(const char *name);
int testy_end(void);

#define TEST_ASSERT(expr, f, l) testy_result(!!(expr), NULL, (f), (l))

// stdout is flushed after the "N test case:" prefix so that, if the code under
// test crashes, the log still shows which test case was running.
#define TESTY_PREFIX(desc) do { printf("\t%d test case: %s%s%s ", ++test_number, TERM_CYAN, (desc), TERM_RESET); fflush(stdout); } while(0)

// simple test harness
#define BEGIN_TESTS()   printf("%sBegin test pass%s...\n", TERM_BRIGHT_MAGENTA, TERM_RESET)
#define TEST(s)         do { TESTY_PREFIX(#s); testy_result(!!(s), #s, __FILE__, __LINE__); } while(0)
#define TESTEX(msg,s)   do { TESTY_PREFIX(msg); testy_result(!!(s), (msg), __FILE__, __LINE__); } while(0)
#define COMMENT(s)      printf("\n\t%s%s%s\n", TERM_BRIGHT_BLUE, s, TERM_RESET)
#define SUITE(s)        do { printf("\nTesting suite %s%s%s...\n", TERM_YELLOW, s, TERM_RESET); test_suites++; testy_suite(s); } while(0)
#define MODULE(s)       do { printf("\nModule %s%s%s...\n", TERM_BRIGHT_MAGENTA, s, TERM_RESET); test_modules++; testy_module(s); } while(0)
#define SKIP_TEST(s)  do { printf("\t%s%s%s %sSKIPPED%s\n", TERM_CYAN, #s, TERM_RESET, TERM_YELLOW, TERM_RESET); test_skipped++; testy_skip(#s); } while(0)
// Exit status is the number of failures, capped at 255: POSIX exit codes are
// 8 bits, so 256 failures would otherwise wrap to 0 and look like success.
#define END_TESTS()     do { printf("\n%sTest pass completed%s.\nEvaluated %s%d%s modules, %s%d%s suites, and %s%d%s tests with %s%d%s failed and %s%d%s skipped test case(s).\n\n", TERM_BRIGHT_MAGENTA, TERM_RESET, TERM_GREEN, test_modules, TERM_RESET, TERM_GREEN, test_suites, TERM_RESET, TERM_GREEN, test_number, TERM_RESET, test_failures ? TERM_BRIGHT_RED : TERM_GREEN, test_failures, TERM_RESET, TERM_YELLOW, test_skipped, TERM_RESET); return testy_end(); } while(0)

#ifndef TRUE
#	define TRUE 1
#endif

#ifndef FALSE
#	define FALSE 0
#endif

#ifndef EPSILON
#   define EPSILON 1e-5
#endif

#ifndef EQUAL_EPSILON
#    define EQUAL_EPSILON(a, b)     (fabs((a) - (b)) < EPSILON)
#endif
    
#ifndef ARRAY_SIZE
#	define ARRAY_SIZE(a)        (sizeof(a)/sizeof(a[0]))
#endif

#ifndef EQUAL_ARRAY
#    define EQUAL_ARRAY(a, b)       !memcmp((a), (b), sizeof(a))
#    define NOT_EQUAL_ARRAY(a, b)   !EQUAL_ARRAY(a, b)
#endif
    
extern int test_number;
extern int test_suites;
extern int test_failures;
extern int test_modules;
extern int test_skipped;

void test_main(int argc, char* argv[]);

#ifdef __cplusplus
    }
#endif

#endif // #ifndef __TEST_H
