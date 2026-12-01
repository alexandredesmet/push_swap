*This project has been created as part of the 42 curriculum by adesmet, nide-wil.*

# push_swap

## Description

`push_swap` sorts a list of distinct integers using two stacks (`a` and `b`) and
only the eleven authorized operations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`,
`rr`, `rra`, `rrb`, `rrr`). The program prints a valid operation sequence
produced by the selected strategy on standard output.

The project embeds four strategies:

- **Simple** — an elementary selection-based approach, `O(n²)`.
- **Medium** — a chunk-based bucket sort, `O(n√n)`.
- **Complex** — a normalized chunk sort with cost-based insertion, `O(n log n)`.
- **Adaptive** — chooses one of the three strategies from the measured disorder
  of the input, which keeps the operation count low on already-sorted and
  nearly-sorted data.

The binary never prints anything on standard output except valid operations.
Diagnostics and the optional benchmark go to standard error.

A bonus `checker` program is also provided. It reads operations on standard input
and reports `OK` when they sort the given stack, `KO` otherwise.

## Instructions

### Compilation

```sh
make          # build ./push_swap
make bonus    # build ./checker (bonus)
make test     # build and run the local debug binary (not required for grading)
make clean    # remove object files
make fclean   # remove object files and binaries
make re       # full rebuild
```

The project is written in C and compiled with `cc -Wall -Wextra -Werror`.
`libft` and `ft_printf` are built from their own Makefiles and then linked into
the final binary.

### Execution

```sh
./push_swap 3 2 1
./push_swap "4 67 3 87 23"
./push_swap --simple 5 4 3 2 1
./push_swap --medium 5 4 3 2 1
./push_swap --complex 5 4 3 2 1
./push_swap --adaptive 5 4 3 2 1
./push_swap --bench --complex 5 4 3 2 1
```

Arguments may be given as separate integers or as one quoted string containing
space-separated integers. Duplicates, non-integers and values outside the
`int` range are rejected with `Error` on standard error and exit status `1`.

### Benchmark mode

`--bench` keeps the operation stream on standard output and writes the following
information to standard error after sorting:

- the computed disorder percentage (two decimals);
- the selected strategy and its theoretical complexity class;
- the total number of operations;
- the number of each operation type (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`,
  `rr`, `rra`, `rrb`, `rrr`).

Example:

```sh
$ ./push_swap --bench --adaptive 5 4 3 2 1 > /dev/null
Disorder: 100.00%
Strategy: Complex
Complexity: O(n log n)
Total operations: 18
sa: 0
sb: 0
...
```

When the input is already sorted (or contains at most one element), no operation
is printed and the benchmark reports the strategy that would have been selected
with zero operations.

## Bonus: checker

`checker` takes the same integer arguments as `push_swap` (strategy options are
not accepted), reads instructions from standard input (one per line) and
executes them on the two stacks. It prints:

- `OK` on standard output when `a` is sorted and `b` is empty;
- `KO` on standard output when the operations do not sort the stacks;
- `Error` on standard error when the arguments or an instruction are invalid.

```sh
$ ./push_swap --adaptive 4 67 3 87 23 | ./checker 4 67 3 87 23
OK
$ printf 'sa\n' | ./checker 3 2 1
KO
```

Without arguments, `checker` exits silently. The bonus sources live in
`bonus/*_bonus.c` and `bonus/checker_bonus.h`, and are compiled only by the
`bonus` rule.

## Algorithms

### Simple strategy — `O(n²)`

The simple strategy repeatedly finds the minimum element of `a`, rotates it to
the top with the cheapest direction (`ra` or `rra`), pushes it to `b`, and finally
pushes everything back to `a`. Each of the `n` iterations scans and rotates a
stack of size `O(n)`, hence `O(n²)` operations in the worst case. This strategy
is intentionally simple and is used as a reference, for very small inputs, and
whenever adaptive detects a low disorder.

### Medium strategy — `O(n√n)`

The medium strategy normalizes the values to ranks (`0 … n-1`), then pushes the
ranks from `a` to `b` using a sliding rank window of width roughly `1.5√n`. It
rotates through `a` and:

- pushes a value at the low edge of the window to `b` and immediately rotates it
  to the bottom with `rb`;
- pushes a value inside the window to `b` normally;
- rotates larger values past with `ra`.

This leaves `b` roughly ordered by rank. The pull phase is deliberately simple:
repeatedly bring the global maximum of `b` to its top with `rb` or `rrb`, then
push it back to `a` with `pa`. Because the higher ranks stay clustered near the
top of `b`, each maximum extraction needs only `O(√n)` rotations, so chunk
construction and the pull phase both stay within `O(n√n)` operations.

The `1.5` window factor was tuned on random inputs to keep the medium regime
comfortably below the 5500-operation target at `n = 500`, without changing the
complexity class.

### Complex strategy — `O(n log n)`

The complex strategy uses the same normalization and chunked push into `b` as
medium, but with only 2 to 4 large fixed chunks depending on `n`, again rotating
the lower fraction of each chunk to the bottom.

Its pull phase is cost-based rather than max-based. Starting from the highest
rank chunk and working downwards, each chunk is split into an upper and a lower
subrange. For every subrange, the strategy scans `b` for the value with the
cheapest combined rotation cost:

- the cost of bringing the insertion target to the top of `a`;
- the cost of bringing the candidate to the top of `b`;
- the combined cost, taking advantage of `rr` and `rrr` when both rotations go
  in the same direction.

The cheapest candidate is inserted at its target position in `a` with the
shortest rotation sequence. This repeats until every range has been pulled, and
a final alignment brings the minimum to the top of `a`. Choosing the cheapest
candidate avoids unnecessary rotations and keeps the phase within the intended
`O(n log n)` operation class.

### Adaptive strategy

The adaptive strategy measures the *disorder* of the input: the fraction of
unordered pairs of elements. If `d` denotes this fraction:

| Disorder | Strategy | Rationale |
|---|---|---|
| `d < 0.2` | Simple | The rotation count is bounded by the number of inversions, which stays low for `d < 0.2`, and the strategy avoids the overhead of chunk construction. |
| `0.2 ≤ d < 0.5` | Medium | A partially disordered array benefits from a square-root decomposition without paying for the full cost-based insertion. |
| `d ≥ 0.5` | Complex | Strongly disordered inputs need the `O(n log n)` strategy to stay below the benchmark thresholds. |

### Complexity summary

| Strategy | Time (operations) | Extra space |
|---|---|---|
| Simple | `O(n²)` | `O(n)` |
| Medium | `O(n√n)` | `O(n)` |
| Complex | `O(n log n)` | `O(n)` |
| Adaptive | `O(n²)` worst case (`O(n log n)` for `d ≥ 0.5`) | `O(n)` |

The two stacks themselves use `O(n)` space, and the rank array adds another
`O(n)`. The sorting helpers use a single `O(n)` temporary array during
normalization, so the total extra space is `O(n)`.

## Error handling

The parser rejects:

- non-integer arguments;
- integers smaller than `INT_MIN` or larger than `INT_MAX`;
- duplicate values;
- empty or whitespace-only arguments;
- unknown options.

On error, `Error` is written to standard error and the program exits with status
`1`. Calling the program without arguments exits silently with status `0`.

## Tests

Every command below is meant to be run from the repository root, after building
the project. The blocks can be copied and pasted as-is.

### Build and basic sorting

```sh
make fclean
make
make bonus

# Every strategy must produce a sorted stack.
for flag in --simple --medium --complex --adaptive; do
    ARG="5 4 3 2 1"
    ./push_swap "$flag" $ARG | ./checker $ARG
done

# An already sorted stack produces no operation.
test -z "$(./push_swap 1 2 3 4 5)" && echo "sorted: OK"

# No argument: no output, exit status 0.
test -z "$(./push_swap)" && echo "no args: OK"
```

### Error handling

```sh
expect_error()
{
    err=$(mktemp)
    if "$@" >/dev/null 2>"$err"; then
        echo "FAIL (no error): $*"
        rm -f "$err"
        return 1
    fi
    if ! grep -qx 'Error' "$err"; then
        echo "FAIL (wrong message): $*"
        rm -f "$err"
        return 1
    fi
    rm -f "$err"
    echo "error OK: $*"
}

expect_error ./push_swap 0 one 2 3
expect_error ./push_swap --simple 3 2 3
expect_error ./push_swap 2147483648
expect_error ./push_swap -2147483649
expect_error ./push_swap ""
expect_error ./push_swap --unknown 1 2 3
```

### Checker

```sh
# Examples from the subject.
printf 'rra\npb\nsa\nrra\npa\n' | ./checker 3 2 1 0   # OK
printf 'sa\nrra\npb\n' | ./checker 3 2 1 0             # KO

# push_swap output must be accepted by the checker.
for flag in --simple --medium --complex --adaptive; do
    ARG=$(shuf -i 0-9999 -n 100 | tr '\n' ' ')
    ./push_swap "$flag" $ARG | ./checker $ARG
done

# Unknown instruction: Error on stderr and exit status 1.
if printf 'xx\n' | ./checker 3 2 1 >/dev/null 2>/tmp/checker_err; then
    echo "FAIL: invalid instruction accepted"
else
    grep -qx 'Error' /tmp/checker_err && echo "invalid instruction: OK"
fi
```

### Benchmark

```sh
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
./push_swap --bench --medium $ARG > /tmp/ops.txt 2> /tmp/bench.txt

test "$(wc -l < /tmp/ops.txt)" -eq \
     "$(awk '/Total operations/ {print $3}' /tmp/bench.txt)" \
    && echo "bench total: OK"
```

The benchmark is written to stderr, so the operation stream stays clean on
stdout.

### Performance

This Python 3 script runs the default (adaptive) strategy several times and checks
the excellent thresholds: 700 operations for `n = 100` and 5500 for `n = 500`.

```python
import random
import statistics
import subprocess

random.seed(42)  # reproducible samples


def run(n, limit, trials=50):
    counts = []
    for _ in range(trials):
        values = random.sample(range(-1_000_000, 1_000_001), n)
        result = subprocess.run(
            ["./push_swap"] + [str(v) for v in values],
            capture_output=True, text=True, check=True)
        counts.append(len(result.stdout.split()))
    print(f"n={n}: min={min(counts)} median={statistics.median(counts):.0f} "
          f"max={max(counts)} limit={limit}")
    if max(counts) >= limit:
        raise SystemExit(f"FAIL: n={n} exceeded the excellent threshold")
    print(f"n={n}: PASS")


for size, threshold in [(100, 700), (500, 5500)]:
    run(size, threshold)
```

Save the block above as `perf_test.py` and run:

```sh
python3 perf_test.py
```

### Memory (optional)

```sh
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
valgrind --leak-check=full --error-exitcode=42 \
    ./push_swap --adaptive $ARG > /dev/null

./push_swap --adaptive $ARG > /tmp/ops.txt
valgrind --leak-check=full --error-exitcode=42 \
    ./checker $ARG < /tmp/ops.txt
```

Both commands must report `ERROR SUMMARY: 0 errors` and no leaks. The local test
binary can also be run with:

```sh
make test
```

## Resources

Classic references used for this project:

- [Big-O notation](https://en.wikipedia.org/wiki/Big_O_notation)
- [Sorting algorithm stability and complexity](https://en.wikipedia.org/wiki/Sorting_algorithm)
- [Bucket sort](https://en.wikipedia.org/wiki/Bucket_sort)
- [Insertion sort](https://en.wikipedia.org/wiki/Insertion_sort)
- [42 Norm](https://github.com/42School/norminette)
- [push_swap visualizer](https://github.com/o-reo/push_swap_visualizer)

### AI usage

AI was used only to format this README (Markdown structure and presentation).
It was not used to write, debug, review or test the code, the algorithms or the
test commands.

The algorithms, data structures and strategy thresholds were designed and
validated by both learners, who remain responsible for every line submitted.

## Contributions

- **adesmet** — parsing and error handling; stack implementation and operation
  counters; simple and medium strategies; Makefile and Norm cleanup; memory
  leak fixes.
- **nide-wil** — complex and adaptive strategies; benchmark output; checker and
  test harness.
- **Both** — bonus `checker`: argument parsing, instruction reader, silent stack
  operations and OK/KO decision, validated against the reference checker.

Both learners reviewed the final code and ran the tests.
