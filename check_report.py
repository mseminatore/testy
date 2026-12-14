"""Checks selftest's TESTY_REPORT output and exit codes.

Usage: python check_report.py path/to/selftest
"""
import json
import os
import subprocess
import sys
import tempfile


def run(exe, *args, report=True):
    env = dict(os.environ)
    path = None
    if report:
        fd, path = tempfile.mkstemp(suffix=".jsonl")
        os.close(fd)
        env["TESTY_REPORT"] = path
    else:
        env.pop("TESTY_REPORT", None)
    proc = subprocess.run([exe, *args], env=env, capture_output=True, text=True)
    records = []
    if path:
        with open(path, encoding="utf-8") as f:
            records = [json.loads(line) for line in f if line.strip()]
        os.remove(path)
    return proc, records


def expect(cond, msg):
    if not cond:
        sys.exit(f"FAIL: {msg}")
    print(f"ok: {msg}")


def main(exe):
    proc, recs = run(exe)
    tests = [r for r in recs if r["type"] == "test"]
    expect(proc.returncode == 1, "mixed run exits with failure count 1")
    expect([(t["desc"], t["result"]) for t in tests] ==
           [("passes", "pass"), ("fails", "fail"), ("not_run()", "skip"), ("1 + 1 == 2", "pass")],
           "one record per test case, in order, with results")
    expect(all(t["suite"] == 'Mixed "quoted"\tsuite' and t["module"] == "Self test" for t in tests),
           "suite and module names are recorded and JSON-escaped")
    expect([t["n"] for t in tests if t["result"] != "skip"] == [1, 2, 3], "test numbers match console output")
    expect(tests[1]["file"].endswith("selftest.c") and tests[1]["line"] > 0, "failures record file and line")
    expect(recs[-1] == {"type": "end", "tests": 3, "failed": 1, "skipped": 1}, "end record summarizes the run")
    expect("debug output from code under test" in proc.stdout, "console output is unchanged")

    proc, recs = run(exe, "many")
    expect(proc.returncode == 255, "300 failures exit with 255, not 300 % 256 = 44")
    expect(recs[-1]["failed"] == 300, "end record has the true failure count")

    proc, recs = run(exe, "exit")
    expect(proc.returncode == 3, "early exit keeps its own exit code")
    expect([r["type"] for r in recs] == ["test"], "early exit leaves results so far and no end record")

    proc, _ = run(exe, report=False)
    expect(proc.returncode == 1, "works without TESTY_REPORT")
    print("all report checks passed")


if __name__ == "__main__":
    main(sys.argv[1])
