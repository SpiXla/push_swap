# Push_swap Architecture

<!-- This document defines the intended module responsibilities and data flow. -->

## Goal

Organize `push_swap` as a small, layered C program: validate input, represent
the stacks, choose a sorting strategy, execute legal operations, and report
the result. This document describes the design only; it does not prescribe or
include implementation code.

## Project layout

```text
.
├── Makefile
├── ARCHITECTURE.md
├── include/
│   ├── push_swap.h
│   └── libft.h                 # Only if using the project's Libft
└── src/
    ├── main.c
    ├── parse.c
    ├── stack.c
    ├── disorder.c
    ├── operations.c
    ├── operation_log.c
    ├── strategy.c
    ├── sort_simple.c
    ├── sort_medium.c
    ├── sort_complex.c
    ├── sort_adaptive.c
    ├── small_sort.c
    └── benchmark.c
```

Keep shared declarations in the project header, but keep implementation
details private to their modules where possible. If the project grows, split
the shared header by responsibility rather than making every source file
depend on unrelated declarations.

## Modules

### Program coordination — `main.c`

Owns the high-level sequence:

1. Parse and validate command-line arguments.
2. Exit silently if no input values were supplied.
3. Build the initial stack and determine whether it is already sorted.
4. Measure disorder and select the requested or adaptive strategy.
5. Run the strategy, recording operations rather than printing during sorting.
6. Write operations to standard output and optional benchmark metrics to
   standard error.
7. Release all owned memory on success and error paths.

`main.c` should coordinate modules, not contain sorting logic.

### Input and options — `parse.c`

Responsible for recognizing stack values, one optional strategy selector, and
the optional `--bench` flag. Options should be accepted regardless of their
position in the argument list.

Validate the entire input before sorting. Reject malformed integers, values
outside the `int` range, duplicate values, unknown options, and conflicting
strategy selectors. On invalid input, print exactly `Error\n` to standard
error and do not emit operations to standard output.

### Stack storage — `stack.c`

Owns stack creation, access, and cleanup. Choose one representation and hide
its details behind stack operations. A circular doubly linked list makes
rotations direct; an array with a top index can reduce allocation overhead.
Either representation is suitable if all operations preserve the same
top-of-stack convention.

The first input value is the top of stack A. Stack B begins empty.

### Disorder measurement — `disorder.c`

Computes a documented disorder percentage from the initial stack. Use the
same definition for adaptive strategy selection and benchmark reporting.
Compute it before sorting, since the original order is what the metric
describes.

### Primitive operations — `operations.c`

Implements the only supported stack mutations: `sa`, `sb`, `ss`, `pa`, `pb`,
`ra`, `rb`, `rr`, `rra`, `rrb`, and `rrr`.

Each operation should:

- Apply the correct stack mutation.
- Handle the operation's no-op cases consistently.
- Record the operation through `operation_log.c`.

Sorting modules must use these operations rather than modifying stack storage
directly. This keeps operation semantics and output accounting centralized.

### Operation recording — `operation_log.c`

Stores operations in execution order and maintains the total and per-operation
counts. Keeping the log until sorting finishes allows output to remain empty
if validation or a reported internal failure occurs before successful
completion.

The log owns its storage and provides one cleanup path. It should report
allocation failures explicitly rather than silently dropping operations.

### Strategy selection — `strategy.c`

Maps the selected option to a strategy and its reported theoretical
complexity:

| Selector | Strategy | Claimed complexity |
| --- | --- | --- |
| `--simple` | Simple | O(n²) |
| `--medium` | Medium | O(n√n) |
| `--complex` | Complex | O(n log n) |
| `--adaptive` or no selector | Adaptive | Depends on selected strategy |

Keep strategy dispatch separate from each algorithm. The adaptive strategy
uses the measured disorder and input size to choose among the embedded
strategies. Document its thresholds and ensure it always selects a valid
strategy, including for very small and already-sorted inputs.

### Sorting strategies

- **`sort_simple.c` — O(n²):** use a selection-style approach, moving values
  into their correct order with stack operations.
- **`sort_medium.c` — O(n√n):** use chunks sized proportional to √n, with
  careful choices of which end of a stack to rotate toward.
- **`sort_complex.c` — O(n log n):** coordinate-compress values to ranks, then
  use binary radix passes. With O(log n) passes and O(n) operations per pass,
  this has O(n log n) operation growth.
- **`sort_adaptive.c`:** select a strategy from the input's disorder and size,
  then dispatch to that strategy. Do not duplicate the sorting algorithms.
- **`small_sort.c`:** handle tiny stack sizes with dedicated minimal
  sequences. Strategies may share these cases where appropriate.

The complexity claims describe operation growth in this model; they do not
prove that a strategy finds the globally shortest possible sequence for every
input. Treat operation minimization as an optimization goal and validate
actual counts against the project's performance targets.

### Benchmark output — `benchmark.c`

When `--bench` is present, report to standard error:

- Initial disorder percentage, formatted to two decimal places.
- The strategy actually used and its theoretical complexity class.
- Total operation count.
- Counts for all eleven operation types, including zero-count operations.

Without `--bench`, print no diagnostic or metric output. The operation stream
always goes to standard output, one operation per line, with no other text.

## Data flow and ownership

```text
arguments
   │
   ▼
parse and validate ── error ──► "Error\n" on stderr
   │
   ▼
stack A + empty stack B
   │
   ├──► measure initial disorder
   │
   ▼
select strategy
   │
   ▼
strategy ──► primitive operations ──► operation log
                                      │
                                      ├──► stdout operation stream
                                      └──► stderr metrics, if requested
```

Pass state explicitly between modules: stacks, operation log, selected
strategy, and benchmark settings. Do not use global variables. Define clear
ownership for stack and log allocations, and ensure every exit path releases
owned memory.

## Makefile expectations

The Makefile builds the `push_swap` executable from the project's source files
and provides `all`, `clean`, `fclean`, and `re` targets. `all` should only
rebuild when inputs have changed; it must not relink an up-to-date binary.
Keep object files in a predictable location and ensure `clean` and `fclean`
remove only generated build artifacts.

## Validation checklist

- No arguments: no output.
- Invalid values, overflow, or duplicates: exactly `Error\n` on stderr.
- Already-sorted input: no operations.
- Every strategy selector works for small, large, sorted, and disordered input.
- Standard output contains only legal operations, one per line.
- Benchmark output is absent unless requested and always goes to stderr.
- Benchmark counts match the operation stream.
- Checker accepts each strategy's output and the measured operation counts
  meet the required performance thresholds.
