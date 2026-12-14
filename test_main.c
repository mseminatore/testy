//------------------------------------------------------
//
// Copyright 2023 Mark Seminatore. All rights reserved.
//------------------------------------------------------
#if defined(_MSC_VER) && !defined(_CRT_SECURE_NO_WARNINGS)
#	define _CRT_SECURE_NO_WARNINGS	// getenv, fopen
#endif

#include <stdio.h>
#include <stdlib.h>
#include "test.h"

#if defined(_WIN32) || defined(_WIN64)
#	include <Windows.h>
#endif

//
int test_number		= 0;
int test_failures 	= 0;
int test_suites 	= 0;
int test_modules 	= 0;
int test_skipped    = 0;

// optional machine-readable report, enabled by the TESTY_REPORT env var
static FILE *report = NULL;
static char current_module[256] = "";
static char current_suite[256] = "";

//------------------------------------------------------
// enable VT100 support in pre Win11 console window
//------------------------------------------------------
int setupConsole()
{
#if defined(_WIN32) || defined(_WIN64)
	// Set output mode to handle virtual terminal sequences
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	if (hOut == INVALID_HANDLE_VALUE)
	{
		return GetLastError();
	}

	DWORD dwMode = 0;
	if (!GetConsoleMode(hOut, &dwMode))
	{
		return GetLastError();
	}

	dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
	if (!SetConsoleMode(hOut, dwMode))
	{
		return GetLastError();
	}
#endif

	return 0;
}

//------------------------------------------------------
// report file helpers (JSON Lines: one object per line)
//------------------------------------------------------
static void report_string(const char *s)
{
	fputc('"', report);
	for (; s && *s; s++)
	{
		unsigned char c = (unsigned char)*s;
		if (c == '"' || c == '\\')
			fprintf(report, "\\%c", c);
		else if (c == '\n')
			fputs("\\n", report);
		else if (c == '\t')
			fputs("\\t", report);
		else if (c < 0x20)
			fprintf(report, "\\u%04x", c);
		else
			fputc(c, report);
	}
	fputc('"', report);
}

static void report_open(void)
{
	const char *path = getenv("TESTY_REPORT");
	if (!path || !*path)
		return;

	report = fopen(path, "w");
	if (!report)
		fprintf(stderr, "testy: cannot open TESTY_REPORT file '%s'\n", path);
}

static void report_test(const char *result, int number, const char *desc, const char *file, int line)
{
	if (!report)
		return;

	fprintf(report, "{\"type\":\"test\",\"n\":%d,\"module\":", number);
	report_string(current_module);
	fputs(",\"suite\":", report);
	report_string(current_suite);
	fputs(",\"desc\":", report);
	report_string(desc);
	fprintf(report, ",\"result\":\"%s\"", result);
	if (file)
	{
		fputs(",\"file\":", report);
		report_string(file);
		fprintf(report, ",\"line\":%d", line);
	}
	fputs("}\n", report);
	fflush(report);	// survive a crash in the next test case
}

static void copy_name(char *dst, size_t size, const char *src)
{
	snprintf(dst, size, "%s", src ? src : "");
}

//------------------------------------------------------
// called by the TEST/TESTEX/SUITE/MODULE/SKIP_TEST macros
//------------------------------------------------------
void testy_result(int passed, const char *desc, const char *file, int line)
{
	if (passed)
	{
		puts(CHECK_MARK);
	}
	else
	{
		puts(X_MARK);
		test_failures++;
		printf("\tTest %sfailed%s at [%s%s:%d%s]\n", TERM_BRIGHT_RED, TERM_RESET, TERM_BRIGHT_RED, file, line, TERM_RESET);
	}
	fflush(stdout);

	report_test(passed ? "pass" : "fail", test_number, desc, file, line);
}

void testy_skip(const char *desc)
{
	fflush(stdout);
	report_test("skip", 0, desc, NULL, 0);
}

void testy_suite(const char *name)
{
	copy_name(current_suite, sizeof(current_suite), name);
}

void testy_module(const char *name)
{
	copy_name(current_module, sizeof(current_module), name);
	current_suite[0] = '\0';
}

int testy_end(void)
{
	if (report)
	{
		// the end record tells a reader the run finished normally,
		// rather than crashing or exiting early
		fprintf(report, "{\"type\":\"end\",\"tests\":%d,\"failed\":%d,\"skipped\":%d}\n",
			test_number, test_failures, test_skipped);
		fclose(report);
		report = NULL;
	}
	fflush(stdout);

	return test_failures > 255 ? 255 : test_failures;
}

//------------------------------------------------------
// test main entry point
//------------------------------------------------------
int main(int argc, char *argv[])
{
	setupConsole();
	report_open();

	BEGIN_TESTS();

    test_main(argc, argv);

	END_TESTS();
}