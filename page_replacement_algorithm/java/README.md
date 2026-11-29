# Page Replacement Simulators (Java)

This folder contains standalone FIFO, LRU, and Optimal simulators plus a
combined comparison program.

| Program | Algorithm |
| --- | --- |
| `FIFO.java` | First-In, First-Out (FIFO) |
| `LRU.java` | Least Recently Used (LRU) |
| `Optimal.java` | Optimal future-use replacement |
| `PageReplacementAll.java` | Runs and compares all three |

`PageReplacement.java` provides the shared input, simulation, and output
functions used by the four launchers.

## Compile and run

From this directory:

```bash
javac PageReplacement.java FIFO.java LRU.java Optimal.java PageReplacementAll.java
java FIFO
java LRU
java Optimal
java PageReplacementAll
```

Input is the number of references, number of frames, then all page numbers.
For example:

```bash
printf '12\n3\n1 2 3 4 1 2 5 1 2 3 4 5\n' | java PageReplacementAll
```

Counts and frame counts must be positive. Page numbers must be non-negative;
the implementation uses `-1` internally to mark an empty frame.

## Line-by-line source and function walkthrough

### `PageReplacement.java`: data and input

- The `Scanner` import reads values from standard input. `EMPTY` marks unused
  frames, and `Algorithm` names the three replacement policies.
- `Input` stores the page array and frame count. `Result` stores a simulation's
  final frame array plus hit and fault totals.
- `readPositive(scanner, prompt, error)` prints the prompt, verifies that the
  next token is an integer greater than zero, and returns it. Invalid input
  produces an error and the sentinel `-1`.
- `readInput()` requests reference count and frame count, allocates the page
  array, and reads every page. It returns `null` on invalid input.
- `findIndex(values, target)` scans an array and returns the first matching
  index, or `-1` if absent. `printFrames(frames)` renders empty entries as dots.
- `algorithmName(algorithm)` makes the Optimal enum readable in trace headings.

### `simulate`: processing each page

`simulate(pages, frameCount, algorithm, showTrace)` is shared by the standalone
and combined programs. Read it in this sequence:

1. Allocate frame and last-use arrays; fill frames with `EMPTY` and timestamps
   with `-1`. Initialize the FIFO pointer and both counters.
2. For each page, call `findIndex`. A returned index means a hit; `-1` means a
   fault.
3. On a hit, increment hits. For LRU only, set that frame's timestamp to the
   current step.
4. On a fault, increment faults. FIFO replaces the pointer's frame and moves
   the pointer circularly. LRU uses an empty slot or the smallest timestamp.
   Optimal uses an empty slot or scans future pages, choosing the resident
   page used latest (or never used again).
5. If requested, print the step, page, frame state, and hit/fault label.
6. Return a `Result` so its arrays and counters can be printed after the run.

`printStandaloneSummary` prints one algorithm's totals and ratios;
`printSummary` prints the equivalent combined comparison. `runStandalone`
reads once, simulates one selected algorithm, and prints its summary.
`runAll` reads once, runs all policies, then prints each result.

### Launcher classes

Each launcher's `main(String[] args)` delegates and exits with the returned
status. `FIFO` selects `Algorithm.FIFO`, `LRU` selects `Algorithm.LRU`,
`Optimal` selects `Algorithm.OPTIMAL`, and `PageReplacementAll` calls
`runAll()`. The algorithm decisions live in `simulate`, not in these thin
entrypoints.

## Worked simulation

Use three frames and references `1 2 3 4 1 2 5 1 2 3 4 5`.
`F` is a page fault; `H` is a hit. Each cell gives the post-reference frames
and result.

| Step | Page | FIFO | LRU | Optimal |
| ---: | ---: | :--- | :--- | :--- |
| 1 | 1 | `[1 . .] F` | `[1 . .] F` | `[1 . .] F` |
| 2 | 2 | `[1 2 .] F` | `[1 2 .] F` | `[1 2 .] F` |
| 3 | 3 | `[1 2 3] F` | `[1 2 3] F` | `[1 2 3] F` |
| 4 | 4 | `[4 2 3] F` | `[4 2 3] F` | `[1 2 4] F` |
| 5 | 1 | `[4 1 3] F` | `[4 1 3] F` | `[1 2 4] H` |
| 6 | 2 | `[4 1 2] F` | `[4 1 2] F` | `[1 2 4] H` |
| 7 | 5 | `[5 1 2] F` | `[5 1 2] F` | `[1 2 5] F` |
| 8 | 1 | `[5 1 2] H` | `[5 1 2] H` | `[1 2 5] H` |
| 9 | 2 | `[5 1 2] H` | `[5 1 2] H` | `[1 2 5] H` |
| 10 | 3 | `[5 3 2] F` | `[3 1 2] F` | `[3 2 5] F` |
| 11 | 4 | `[5 3 4] F` | `[3 4 2] F` | `[4 2 5] F` |
| 12 | 5 | `[5 3 4] H` | `[3 4 5] F` | `[4 2 5] H` |

FIFO finishes with 3 hits and 9 faults; LRU with 2 hits and 10 faults;
Optimal with 5 hits and 7 faults. A hit ratio is `hits / 12`; the fault ratio
is `faults / 12`.
