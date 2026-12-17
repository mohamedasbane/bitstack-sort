*Built as part of the 1337 / 42 curriculum by masbane.*

# BitStack Sort

> Two-stack integer sorting engine in C using coordinate compression and binary LSD radix sort, with an independent `checker` verifier and live terminal visualizer.

Originally developed for the 42 `push_swap` algorithmic challenge: sort a stack of arbitrary 32-bit signed integers in ascending order using only two stacks (`A` and `B`) and a restricted instruction set.

Includes the **`checker` bonus** (independent verifier reading instructions from `stdin`), an automated **test & benchmark runner**, and a **live ANSI terminal visualizer**.

---

## Architecture & Strategy

```text
argv ─▶ parse_args (validate ints, bounds, duplicates)
     ─▶ is_sorted? ──(yes)──▶ exit 0 (zero output)
     ─▶ index_stack (coordinate compression → 0..N-1)
     ─▶ N ≤ 5  ──▶ sort_small (optimal 3-sort + shortest-path min extraction)
     ─▶ N > 5  ──▶ radix_sort (binary LSD radix sort with early sorted-exit)
```

### Key Implementation Details

- **Coordinate compression (`index.c`)**: Maps arbitrary signed integers (`INT_MIN` to `INT_MAX`) to contiguous ranks `0..N-1`, enabling bitwise LSD radix sort on negative values without sign-bit overhead.
- **Small-stack solver (`sort_small.c`)**: Handles 2–3 elements in at most 2 moves, and 4–5 elements by rotating the minimum element via the shortest direction (`ra` vs `rra`) to stack `B`.
- **Binary Radix Sort (`radix.c`)**: Processes bits from LSB to MSB, pushing `0`-bits to stack `B` (`pb`) and rotating `1`-bits on stack `A` (`ra`), with early exit if `A` becomes sorted before the final bit pass.
- **Silent core primitives (`swap.c`, `push.c`, `rotate.c`, `reverse_rotate.c`)**: Shared by both `push_swap` (emitting instructions) and `checker` (executing instructions silently), ensuring `ss`, `rr`, and `rrr` emit a single combined operation.

---

## Benchmarks

Measured across 20 random permutations per input size and verified with `./checker`:

| Input Size (`N`) | Min Ops | Avg Ops | Max Ops | Complexity | Verified |
| ---------------- | ------- | ------- | ------- | ---------- | -------- |
| 3                | 0       | 1.2     | 2       | $O(1)$     | 20/20 OK |
| 5                | 6       | 7.8     | 10      | $O(1)$     | 20/20 OK |
| 10               | 65      | 65.0    | 65      | $O(N \log N)$ | 20/20 OK |
| 50               | 467     | 467.0   | 467     | $O(N \log N)$ | 20/20 OK |
| 100              | 1,084   | 1,084.0 | 1,084   | $O(N \log N)$ | 20/20 OK |
| 500              | 6,784   | 6,784.0 | 6,784   | $O(N \log N)$ | 20/20 OK |

---

## Build & Usage

### Build

```bash
make          # Build ./push_swap
make bonus    # Build ./checker
make fclean   # Remove object files and binaries
make re       # Full rebuild
```

### Run `push_swap`

Accepts separate arguments, space/tab-separated quoted strings, or a mix of both:

```bash
./push_swap 4 67 3 87 23
./push_swap "4 67 3" 87 23
```

### Verify with `checker` (Bonus)

```bash
ARG=$(shuf -i -1000-1000 -n 100)
./push_swap $ARG | ./checker $ARG
# Output: OK
```

### Test Suite, Benchmark & Terminal Visualizer

```bash
make test     # Run edge-case & randomized verification tests
make bench    # Run multi-size operation count benchmarks
make viz      # Watch 20 elements sort live in your terminal
```

Custom visualizer size and speed:

```bash
python3 tools/bench_and_viz.py --viz 30 --delay 0.02
```

---

## Allowed Operations

| Operation       | Effect |
| --------------- | ------ |
| `sa`, `sb`, `ss` | Swap the top two elements of stack `A`, stack `B`, or both |
| `pa`, `pb`      | Push the top element from `B` to `A` (`pa`) or from `A` to `B` (`pb`) |
| `ra`, `rb`, `rr` | Rotate stack `A`, `B`, or both upwards (first element becomes last) |
| `rra`, `rrb`, `rrr` | Reverse-rotate stack `A`, `B`, or both downwards (last element becomes first) |

### Input Validation

- Rejects non-integers, empty/whitespace-only arguments, duplicates, and 32-bit signed integer overflows (`< -2147483648` or `> 2147483647`) by writing `Error\n` to `stderr` and exiting with status `1`.
- Produces no output and exits with `0` when given no arguments or an already sorted stack.

---

## Project Structure

```text
push_swap/
├── main.c              # Entry point
├── push_swap.c         # Strategy dispatcher
├── push_swap.h         # Shared types and prototypes
├── parsing.c           # Argument parsing & duplicate detection
├── split.c             # Whitespace tokenizer
├── atoi.c              # Strict 32-bit integer parser with overflow checks
├── stack.c             # Stack allocation, cleanup & error exit
├── index.c             # Coordinate compression (0..N-1)
├── sort_small.c        # Specialized sorting for 2..5 elements
├── radix.c             # Binary LSD radix sort
├── swap.c              # sa / sb + silent swap_raw
├── push.c              # pa / pb + silent push_raw
├── rotate.c            # ra / rb + silent rotate_raw
├── reverse_rotate.c    # rra / rrb + silent rev_rotate_raw
├── smart.c             # Combined operations (ss / rr / rrr)
├── utils.c             # is_sorted, find_min, find_max, max_bits
├── bonus/
│   └── checker.c       # Independent instruction verifier
├── tools/
│   └── bench_and_viz.py # Automated test suite, benchmark & ANSI visualizer
└── Makefile
```
