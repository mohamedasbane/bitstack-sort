#!/usr/bin/env python3
"""Test suite, benchmark, and ANSI terminal visualizer for push_swap."""

from __future__ import annotations

import argparse
import random
import statistics
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PUSH_SWAP = ROOT / "push_swap"
CHECKER = ROOT / "checker"

RESET = "\033[0m"
BOLD = "\033[1m"
CYAN = "\033[96m"
GREEN = "\033[92m"
YELLOW = "\033[93m"
RED = "\033[91m"
DIM = "\033[90m"


def run_push_swap(args: list[str]) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [str(PUSH_SWAP), *args],
        capture_output=True,
        text=True,
        check=False,
    )


def verify_with_checker(args: list[str], ops: str) -> str:
    res = subprocess.run(
        [str(CHECKER), *args],
        input=ops,
        capture_output=True,
        text=True,
        check=False,
    )
    return (res.stdout or res.stderr).strip()


def apply_op(a: list[int], b: list[int], op: str) -> None:
    if op == "sa" and len(a) >= 2:
        a[0], a[1] = a[1], a[0]
    elif op == "sb" and len(b) >= 2:
        b[0], b[1] = b[1], b[0]
    elif op == "ss":
        apply_op(a, b, "sa")
        apply_op(a, b, "sb")
    elif op == "pa" and b:
        a.insert(0, b.pop(0))
    elif op == "pb" and a:
        b.insert(0, a.pop(0))
    elif op == "ra" and len(a) >= 2:
        a.append(a.pop(0))
    elif op == "rb" and len(b) >= 2:
        b.append(b.pop(0))
    elif op == "rr":
        apply_op(a, b, "ra")
        apply_op(a, b, "rb")
    elif op == "rra" and len(a) >= 2:
        a.insert(0, a.pop())
    elif op == "rrb" and len(b) >= 2:
        b.insert(0, b.pop())
    elif op == "rrr":
        apply_op(a, b, "rra")
        apply_op(a, b, "rrb")
    else:
        raise ValueError(f"Unknown op: {op}")


def run_tests() -> int:
    if not PUSH_SWAP.is_file() or not CHECKER.is_file():
        print(f"{RED}Build both targets first: make && make bonus{RESET}")
        return 1

    failures = 0

    def expect_error(label: str, args: list[str]) -> None:
        nonlocal failures
        res = run_push_swap(args)
        ok = res.returncode != 0 and res.stderr.strip() == "Error"
        status = f"{GREEN}PASS{RESET}" if ok else f"{RED}FAIL{RESET}"
        print(f"  [{status}] error case: {label}")
        if not ok:
            print(f"         rc={res.returncode}, stderr={res.stderr!r}")
            failures += 1

    def expect_sorted(label: str, args: list[str], max_ops: int | None = None) -> None:
        nonlocal failures
        res = run_push_swap(args)
        ops = [line for line in res.stdout.splitlines() if line.strip()]
        verdict = verify_with_checker(args, res.stdout)
        ok = res.returncode == 0 and verdict == "OK"
        if max_ops is not None and len(ops) > max_ops:
            ok = False
        status = f"{GREEN}PASS{RESET}" if ok else f"{RED}FAIL{RESET}"
        print(f"  [{status}] {label}: {len(ops)} ops -> checker={verdict}")
        if not ok:
            failures += 1

    print(f"{BOLD}Running push_swap & checker test suite...{RESET}")
    # No-arg & already sorted
    res0 = run_push_swap([])
    if res0.returncode != 0 or res0.stdout != "":
        print(f"  [{RED}FAIL{RESET}] no args should exit 0 silently")
        failures += 1
    else:
        print(f"  [{GREEN}PASS{RESET}] no arguments -> silent exit 0")

    expect_sorted("single element", ["42"], max_ops=0)
    expect_sorted("already sorted", ["1", "2", "3", "4", "5"], max_ops=0)
    expect_sorted("INT_MIN / INT_MAX", ["-2147483648", "0", "2147483647"], max_ops=0)
    expect_sorted("reverse INT bounds", ["2147483647", "0", "-2147483648"], max_ops=3)
    expect_sorted("quoted string with tabs/spaces", ["3\t1   2"])
    expect_sorted("mixed quoted & separate args", ["5 2", "4", "1 3"], max_ops=12)

    # Error handling
    expect_error("empty string", [""])
    expect_error("whitespace only", ["   \t  "])
    expect_error("empty arg mixed", ["1", "", "2"])
    expect_error("duplicates", ["3", "1", "3"])
    expect_error("non-numeric", ["1", "abc", "2"])
    expect_error("sign only", ["+"])
    expect_error("overflow INT_MAX+1", ["2147483648"])
    expect_error("underflow INT_MIN-1", ["-2147483649"])

    # Exhaustive 3-element permutations & random 5 / 100 / 500
    rng = random.Random(42)
    for size, trials, cap in [(3, 6, 3), (5, 20, 12), (100, 10, None), (500, 5, None)]:
        worst = 0
        for _ in range(trials):
            nums = [str(x) for x in rng.sample(range(-10000, 10000), size)]
            res = run_push_swap(nums)
            ops = [line for line in res.stdout.splitlines() if line.strip()]
            verdict = verify_with_checker(nums, res.stdout)
            worst = max(worst, len(ops))
            if res.returncode != 0 or verdict != "OK" or (cap and len(ops) > cap):
                print(f"  [{RED}FAIL{RESET}] size={size} ops={len(ops)} verdict={verdict}")
                failures += 1
                break
        else:
            print(f"  [{GREEN}PASS{RESET}] random n={size} ({trials} trials, max={worst} ops)")

    print(f"\nResult: {GREEN if failures == 0 else RED}{failures} failure(s){RESET}")
    return 1 if failures else 0


def run_benchmark(trials: int) -> int:
    if not PUSH_SWAP.is_file() or not CHECKER.is_file():
        print(f"{RED}Build both targets first: make && make bonus{RESET}")
        return 1
    rng = random.Random(1337)
    print(f"{BOLD}Push Swap Benchmark ({trials} trials per size){RESET}")
    print(f"{'Size':>6} | {'Min':>6} | {'Avg':>8} | {'Max':>6} | {'Verified'}")
    print("-" * 46)
    for size in (3, 5, 10, 50, 100, 500):
        counts: list[int] = []
        ok_count = 0
        for _ in range(trials):
            nums = [str(x) for x in rng.sample(range(-100000, 100000), size)]
            res = run_push_swap(nums)
            ops = [line for line in res.stdout.splitlines() if line.strip()]
            counts.append(len(ops))
            if verify_with_checker(nums, res.stdout) == "OK":
                ok_count += 1
        avg = statistics.mean(counts)
        print(
            f"{size:>6} | {min(counts):>6} | {avg:>8.1f} | {max(counts):>6} | "
            f"{GREEN}{ok_count}/{trials} OK{RESET}"
        )
    return 0


def render_stacks(a: list[int], b: list[int], rank: dict[int, int], step: int,
                  total: int, last_op: str, max_bar: int = 24) -> str:
    n = len(rank)
    rows = max(len(a), len(b), 1)
    lines = [
        f"\033[H\033[J{BOLD}PUSH_SWAP VISUALIZER{RESET}  "
        f"{DIM}step {step}/{total}  op: {YELLOW}{last_op or 'INIT'}{RESET}\n",
        f"  {'STACK A':<{max_bar + 6}}   {'STACK B':<{max_bar + 6}}",
        "  " + "-" * (max_bar + 6) + "   " + "-" * (max_bar + 6),
    ]
    for i in range(rows):
        if i < len(a):
            bar_len = max(1, round((rank[a[i]] + 1) / n * max_bar))
            left = f"{a[i]:>4} {CYAN}{'█' * bar_len}{RESET}{' ' * (max_bar - bar_len)}"
        else:
            left = " " * (max_bar + 5)
        if i < len(b):
            bar_len = max(1, round((rank[b[i]] + 1) / n * max_bar))
            right = f"{b[i]:>4} {YELLOW}{'█' * bar_len}{RESET}"
        else:
            right = ""
        lines.append(f"  {left}    {right}")
    return "\n".join(lines)


def run_visualizer(count: int, delay: float) -> int:
    if not PUSH_SWAP.is_file():
        print(f"{RED}Build push_swap first: make{RESET}")
        return 1
    nums = random.sample(range(1, count * 3), count)
    res = run_push_swap([str(x) for x in nums])
    ops = [line.strip() for line in res.stdout.splitlines() if line.strip()]
    rank = {v: i for i, v in enumerate(sorted(nums))}
    a, b = list(nums), []
    print(render_stacks(a, b, rank, 0, len(ops), ""))
    time.sleep(delay * 3)
    for idx, op in enumerate(ops, start=1):
        apply_op(a, b, op)
        print(render_stacks(a, b, rank, idx, len(ops), op))
        time.sleep(delay)
    print(f"\n{GREEN}{BOLD}Sorted in {len(ops)} operations!{RESET}")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description="push_swap test/bench/visualizer")
    parser.add_argument("--test", action="store_true", help="Run test suite")
    parser.add_argument("--bench", action="store_true", help="Run benchmarks")
    parser.add_argument("--trials", type=int, default=20, help="Benchmark trials")
    parser.add_argument("--viz", type=int, metavar="N", help="Visualize sorting N numbers")
    parser.add_argument("--delay", type=float, default=0.04, help="Visualizer delay (s)")
    args = parser.parse_args()

    if args.viz:
        return run_visualizer(args.viz, args.delay)
    if args.bench:
        return run_benchmark(args.trials)
    return run_tests()


if __name__ == "__main__":
    sys.exit(main())
