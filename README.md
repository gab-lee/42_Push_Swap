*This project has been created as part of the 42 curriculum by jiechang, gabrlee.*

# 42_Push_swap

## Description

push_swap sorts a list of integers using two stacks (`a` and `b`) and a limited
set of operations, and prints the operations it used to stdout, one per line.

| Operation            | Effect                                          |
|----------------------|-------------------------------------------------|
| `sa`, `sb`, `ss`     | Swap the top two elements of `a`, `b`, or both  |
| `pa`, `pb`           | Move the top element of one stack onto `a`, `b` |
| `ra`, `rb`, `rr`     | Rotate up: the top element goes to the bottom   |
| `rra`, `rrb`, `rrr`  | Rotate down: the bottom element goes to the top |

The program has four strategies:

| Flag         | Strategy                        | Complexity (in operations) |
|--------------|---------------------------------|----------------------------|
| `--simple`   | Selection sort                  | O(n²)                      |
| `--medium`   | Chunk sort                      | O(n√n)                     |
| `--complex`  | Binary radix sort               | O(n log n)                 |
| `--adaptive` | Chosen from the input (default) | depends on disorder        |

`--bench` additionally prints to stderr: the disorder (% with two decimals), the
strategy and its complexity class, the total operation count and the count of
each operation type.

## Instructions

```
make            # builds push_swap
make bonus      # builds push_swap and checker
make clean      # removes object files
make fclean     # removes objects, libraries and binaries
make re         # fclean + all

./push_swap [--simple|--medium|--complex|--adaptive] [--bench] <integers...>
./checker <integers...>      # reads operations from stdin
```

Examples:

```
./push_swap 2 1 3 6 5 8
./push_swap --complex 4 67 3 87 23 | ./checker 4 67 3 87 23
./push_swap --bench $(shuf -i 0-9999 -n 500) 2> bench.txt >/dev/null
```

### Using the checker

Build both programs with `make bonus`, then give it the same numbers you want to check. It
reads one operation per line from standard input.

**Check the output of `push_swap`** by piping it in, with the same numbers on
both sides:

```
$ ./push_swap 4 67 3 87 23 | ./checker 4 67 3 87 23
OK
```

**Type the operations yourself:** run it, enter one operation per line, then
press `Ctrl+D` on an empty line to get the result.

```
$ ./checker 3 2 1
sa
rra
OK
```

**Send a fixed list of operations** with `printf`:

```
$ printf 'sa\n' | ./checker 3 2 1
KO
```

| Output  | Meaning |
|---------|---------|
| `OK`    | `a` is sorted and `b` is empty |
| `KO`    | `a` is not sorted, or `b` still holds elements |
| `Error` | Invalid numbers or an invalid instruction (see below) |

> [!WARNING]
> **What leads to an error.** Both programs print `Error` followed by a newline
> on stderr.
>
> | Cause | Example |
> |-------|---------|
> | An argument that is not an integer | `abc`, `1.5`, `+` |
> | An argument with no number in it | `""`, `" "` |
> | A value outside the `int` range | `2147483648`, `-2147483649` |
> | Duplicate values, even when written differently | `1 1`, `1 +1`, `0 -0`, `01 1` |
> | A flag placed after the first number | `1 2 --bench` |
> | An unknown flag | `--fast 1 2` |
> | Flags with no numbers | `--bench`, `--simple` |
>
> `checker` also reports an error for an unknown instruction (`SA`, `xx`), an
> empty line, or extra spaces around an instruction (`sa `).
>
> These are **not** errors: an argument holding several numbers separated by
> spaces (`"3 2 1"`, `"3 2" 1`, `" 3"`), which is read as separate numbers;
> running with no arguments prints nothing; an
> already sorted list prints no operations; if several strategy flags are given,
> the last one is used.

## File structure

```
.
├── Makefile
├── README.md
├── push_swap.h                  # types, prototypes
├── push_swap.c                  # main: parses input, runs a strategy
├── algorithm/
│   ├── adaptive.c               # picks a strategy from the disorder
│   ├── benchmark.c              # --bench report
│   ├── complex.c                # binary radix sort
│   ├── complex_helper.c         # ranking, replay of operations on stack a
│   ├── disorder_metric.c        # disorder computation
│   ├── medium.c                 # chunk sort
│   └── simple.c                 # selection sort
├── operations/
│   ├── call_op.c                # records and runs an operation by name
│   ├── push.c                   # pa, pb
│   ├── r_rotate.c               # rra, rrb, rrr
│   ├── rotate.c                 # ra, rb, rr
│   └── swap.c                   # sa, sb, ss
├── utility/
│   ├── call_strategy.c          # runs the strategy named by a flag
│   ├── check_valid_lst.c        # rejects duplicates
│   ├── create_stack.c           # builds stack a
│   ├── del.c                    # no-op delete for ft_lstclear
│   ├── handle_error.c           # prints the error message
│   ├── parse_input.c            # reads flags and integers
│   └── print_ops.c              # prints the operation list
├── bonus/
│   ├── checker_bonus.c          # checker program
│   └── checker_bonus.h
├── ft_dprintf/                  # builds ft_dprintf.a
│   ├── Makefile
│   ├── ft_dprintf.c
│   ├── ft_dprintf.h
│   ├── handles/
│   │   ├── handle_nbr.c         # %d, %i, %f, %%
│   │   └── handle_s.c           # %s
│   └── utility/
│       ├── put_and_count.c      # writes to the file descriptor
│       └── safe_call.c          # replaces NULL with an empty string
├── get_next_line/               # builds get_next_line.a (used by checker)
│   ├── Makefile
│   ├── get_next_line.c
│   ├── get_next_line.h
│   └── get_next_line_utils.c
└── libft/                       # builds libft.a
    ├── Makefile
    ├── libft.h
    └── ft_*.c
```

## Data structures

| Type       | Fields                                         | Purpose |
|------------|------------------------------------------------|---------|
| `t_stack`  | `content`, `next` (alias of `t_list`)          | One element of stack `a` or `b`; the integer is stored in `content` |
| `t_lst_op` | `content`, `next` (alias of `t_list`)          | One recorded operation, such as `"ra"` |
| `t_input`  | `lst`, `size`, `strat`, `bench`                | Parsed command line |
| `t_bench`  | `disorder`, `strategy`, `complexity`, counters | Values shown by `--bench` |

## Algorithms

All strategies follow the same prototype:

```c
int	strategy(t_stack **stack_a, t_lst_op **lst_op);
```

Each one sorts the stack, appends the operations it applies to `lst_op`, and
returns `0` on success or `-1` on failure.

| Function   | File         | Type of sort        | Variant | Operations |
|------------|--------------|---------------------|---------|------------|
| `simple`   | `simple.c`   | Selection sort      | Extracts the minimum, rotating in the shorter direction; sorts the last three directly | O(n²) |
| `medium`   | `medium.c`   | Chunk (bucket) sort | Sliding window of ranks, about 1.5√n wide | O(n√n) |
| `complex`  | `complex.c`  | Radix sort          | Binary, least significant bit first, on ranks | O(n log n) |
| `adaptive` | `adaptive.c` | Hybrid              | Chooses one of the three above from the input size and disorder | depends on choice |

### Simple: selection sort

1. While `a` holds more than three elements, find the smallest, bring it to the
   top with `ra` or `rra` (whichever is shorter), and push it to `b`.
2. Sort the remaining elements with at most two operations.
3. Push everything back with `pa`. The largest of the pushed values is on top of
   `b`, so `a` ends up in order.

There are up to n passes, each costing up to about n/2 rotations, which gives
O(n²) operations. It is short and suits small or nearly sorted lists.

### Medium: chunk sort

The rank of a value is the number of values smaller than it. The window width is
`⌊√n⌋ * 3 / 2`.

1. **Push to `b`.** Look at the top of `a`, with `pushed` elements already moved:
   - if its rank is above `pushed + width`, rotate `a` (`ra`);
   - otherwise push it (`pb`), and if its rank is below `pushed`, also send it to
     the bottom of `b` (`rb`).

   This leaves `b` roughly ordered, with larger values near its two ends.
2. **Push back.** Repeatedly rotate the largest value in `b` to the top, in the
   shorter direction, and push it to `a`.

The window keeps each value close to where it will be needed, which limits the
rotations to the order of √n per element and gives O(n√n) operations.

### Complex: binary radix sort with ranking

A radix sort orders numbers one digit at a time instead of comparing them with
each other. Here the digits are bits, starting with the least significant one.

**Ranking.** Each value is first replaced by its rank, from `0` to `n - 1`. This
handles negative numbers, keeps the order of the values, and limits the number of
bits to about log₂ n. The sort runs on this ranked copy of the stack.

**One pass per bit.** For each of the n elements, taken from the top of `a`:

- if the current bit is `0`, push it to `b` (`pb`);
- if the current bit is `1`, keep it in `a` (`ra`).

Then push everything back with `pa`. All elements with a `0` bit now come before
those with a `1` bit. Within each group, elements keep the order set by the
earlier passes, so after the last bit the whole stack is sorted.

**Example** with `42 -7 15 3` (top of the stack on the left):

| Step        | Stack `a` (ranks) | In binary     | Operations          |
|-------------|-------------------|---------------|---------------------|
| Ranked      | `3 0 2 1`         | `11 00 10 01` |                     |
| After bit 0 | `0 2 3 1`         | `00 10 11 01` | `ra pb pb ra pa pa` |
| After bit 1 | `0 1 2 3`         | `00 01 10 11` | `pb ra ra pb pa pa` |

Finally, the recorded operations are replayed on the original stack.

**Cost.** There are about log₂ n passes of at most 2n operations each, which
gives O(n log n) operations. Ranking takes O(n²) comparisons but adds no
operations.

### Adaptive

| Condition             | Strategy used         | Operations |
|-----------------------|-----------------------|------------|
| 10 elements or fewer  | `simple`              | O(n²)      |
| Disorder = 0          | none (already sorted) | none       |
| Disorder < 0.2        | `simple`              | O(n²)      |
| 0.2 ≤ disorder < 0.5  | `medium`              | O(n√n)     |
| Disorder ≥ 0.5        | `complex`             | O(n log n) |

The size check comes first. Nearly sorted lists go to `simple`, partly sorted
ones to `medium`, and heavily disordered ones to `complex`, whose number of
passes does not depend on the starting order.

**Space complexity.** All strategies keep the n values in stack `a` and stack
`b` combined, so the stacks always use O(n) memory. The operations only relink
nodes and never copy values. The extra memory comes from two sources. The first
is the recorded operation list, which stores one node per operation, so it grows
with the operation count: O(n²) for `simple`, O(n√n) for `medium` and
O(n log n) for `complex`. The second is `complex`, which also builds a ranked
copy of stack `a` (O(n)). The disorder metric and the selection of the strategy
use O(1) extra space. The operation list therefore dominates, and the space
bound of each regime equals its time bound: O(n²), O(n√n) and O(n log n) for
disorder below 0.2, from 0.2 to 0.5, and 0.5 or above.

### Thresholds

The adaptive strategy uses three thresholds.

| Threshold            | Value | Origin |
|----------------------|-------|--------|
| Low / medium disorder | 0.2   | Fixed by the subject |
| Medium / high disorder | 0.5  | Fixed by the subject |
| Small input size     | 10 elements | Our choice |

**Disorder thresholds (0.2 and 0.5).** The subject sets these values and the
complexity class required in each regime, so they are not tunable. Below 0.2 the
list is close to sorted and `simple` is used. From 0.2 up to 0.5 the list is
partly sorted and `medium` is used. From 0.5 up, the list is heavily disordered
and `complex` is used, because its operation count does not depend on the
starting order.

**Size threshold (10 elements).** The size check comes before the disorder check.
Radix sort always makes one pass per bit of the largest rank, and each pass
touches every element, so on a few elements its fixed cost is larger than the
cost of selection sort. We measured the average number of operations on 200
random lists per size:

| Elements | `simple` | `medium` | `complex` |
|----------|----------|----------|-----------|
| 6        | 10.8     | 16.9     | 29.0      |
| 8        | 18.5     | 24.2     | 36.0      |
| 10       | 27.1     | 31.8     | 65.0      |
| 11       | 31.5     | 35.3     | 71.0      |
| 12       | 37.0     | 39.6     | 76.0      |

`simple` is the cheapest strategy at every size in this range, so lists of 10
elements or fewer always use it, whatever their disorder. We stopped at 10 as a
round limit for lists small enough that the choice of strategy does not matter
for the operation count. `simple` is still cheapest at 11 and 12, so this limit is
conservative. The `--simple`, `--medium` and `--complex` flags still force their
own strategy at any size.

## Disorder metric

Measured on the initial stack `a`: the number of pairs `(i, j)` with `i < j` and
`a[i] > a[j]`, divided by the total number of pairs. `0` means sorted and `1`
means fully reversed. It takes O(n²) comparisons and no operations.

## Function reference

Return convention: `0` success, `-1` failure, unless stated otherwise.

### Operations

Each operation takes the stack it acts on first and the other stack second, so
the `b` variants reuse the same function with the arguments swapped.

| Function   | File         | What it does | Operations |
|------------|--------------|--------------|------------|
| `swap`     | `swap.c`     | Swaps the first two nodes of the first stack | `sa`, `sb`, `ss` |
| `push`     | `push.c`     | Moves the top of the second stack onto the first | `pa`, `pb` |
| `rotate`   | `rotate.c`   | Moves the first node to the bottom | `ra`, `rb`, `rr` |
| `r_rotate` | `r_rotate.c` | Moves the last node to the top | `rra`, `rrb`, `rrr` |
| `do_op`    | `call_op.c`  | Runs an operation by name | all except `ss` |
| `call_op`  | `call_op.c`  | Records an operation, then runs it | used by the strategies |

The checker handles `ss` by calling `swap` on both stacks.

### Other functions

| Function            | File                | What it does |
|---------------------|---------------------|--------------|
| `get_lst_and_strat` | `parse_input.c`     | Reads the flags, splits each argument on spaces and converts the integers |
| `free_split`        | `del.c`             | Frees the array returned by `ft_split` |
| `check_valid_lst`   | `check_valid_lst.c` | Returns `-1` if there are duplicates |
| `create_stack`      | `create_stack.c`    | Builds stack `a`; returns `NULL` on failure |
| `call_strategy`     | `call_strategy.c`   | Runs the strategy named by a flag |
| `compute_disorder`  | `disorder_metric.c` | Returns the disorder, from 0.0 to 1.0 |
| `rank_stack`        | `complex_helper.c`  | Returns a copy of the stack holding ranks |
| `sort_stack_a`      | `complex_helper.c`  | Replays the recorded operations on stack `a` |
| `benchmark`         | `benchmark.c`       | Prints the `--bench` report |
| `print_ops`         | `print_ops.c`       | Prints the recorded operations |
| `handle_error`      | `handle_error.c`    | Writes `Error` to stderr and returns `-1` |

## Checker

`checker` (in `bonus/`) verifies that a list of operations really sorts a list
of numbers. It does not sort anything itself: it applies the operations it is
given and inspects the result.

1. **Build the stack.** The arguments are parsed and checked in the same way as
   in `push_swap`, then placed in stack `a`. Stack `b` starts empty. With no
   arguments, the program exits without output.
2. **Read with `get_next_line`.** `get_next_line(0)` returns one line from
   standard input at a time, until it returns `NULL` at the end of the input.
3. **Validate.** The newline is trimmed, and the line must exactly match one of
   the eleven operations.
4. **Apply.** The operation is run on `a` and `b` straight away, using the same
   functions as `push_swap` (`ss` swaps both stacks). Each line is freed before
   the next one is read. An operation that cannot apply, such as `pa` with an
   empty `b`, does nothing.
5. **Report.** At the end of the input, it prints `OK` if `a` is in ascending
   order and `b` is empty, otherwise `KO`. At the first invalid line it stops
   reading and prints `Error` on stderr.

Both stacks are freed before the program exits.

## Libraries

- **`libft`**: our C utility library, including the `t_list` helpers.
- **`ft_dprintf`**: based on the mandatory part of our `ft_printf`. It takes a
  file descriptor first, `int ft_dprintf(int fd, const char *str, ...)`, and
  supports `%d`, `%i`, `%s`, `%f` and `%%`. `%f` prints two decimals; the integer
  part must fit in an `int`, and infinity and NaN are not supported.
- **`get_next_line`**: reads the checker's instructions line by line.

## Contributions

| Part                             | Author   |
|----------------------------------|----------|
| Operations: push, rotate         | jiechang |
| Operations: swap, reverse rotate | gabrlee  |
| Disorder metric                  | jiechang |
| Input validation                 | gabrlee  |
| Simple and Medium algorithms     | jiechang |
| Complex algorithm                | gabrlee  |
| Operation list printing          | gabrlee  |

Both authors understand and can explain all parts of the code.

## Resources

- Big-O notation: https://en.wikipedia.org/wiki/Big_O_notation
- Selection sort: https://en.wikipedia.org/wiki/Selection_sort
- Bucket sort: https://en.wikipedia.org/wiki/Bucket_sort
- Radix sort: https://en.wikipedia.org/wiki/Radix_sort
- Radix sort video: https://www.youtube.com/watch?v=XiuSW_mEn7g

**AI usage:** Claude Code was used to update the Makefiles, reorganise files, fix Norminette errors (tabs vs spaces) and write this README. Claude Code also reviewed the code for correctness. It did not write the source code.
