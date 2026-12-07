# Page Replacement Simulators (C++)

This folder is the C++ version of the C page-replacement project. It includes
three standalone simulators and one program that compares them:

| Program | Algorithm |
| --- | --- |
| `fifo.cpp` | First-In, First-Out (FIFO) |
| `lru.cpp` | Least Recently Used (LRU) |
| `optimal.cpp` | Optimal future-use replacement |
| `page_replacement.cpp` | Runs and compares all three |

`pra.hpp` handles shared input and output. Policy implementations live in
`fifo_algorithm.hpp`, `lru_algorithm.hpp`, and `optimal_algorithm.hpp`; each
entrypoint calls the selected policy. Each program is compiled separately.

## Build and run

From this directory:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic fifo.cpp -o fifo
g++ -std=c++17 -Wall -Wextra -pedantic lru.cpp -o lru
g++ -std=c++17 -Wall -Wextra -pedantic optimal.cpp -o optimal
g++ -std=c++17 -Wall -Wextra -pedantic page_replacement.cpp -o page_replacement
./page_replacement
```

Each program requests, in order, the number of page references, the number of
frames, and the page numbers. The same input can be piped in:

```bash
printf '12\n3\n1 2 3 4 1 2 5 1 2 3 4 5\n' | ./page_replacement
```

Counts and frame counts must be positive. Page numbers must be non-negative;
`-1` is reserved internally to represent an empty frame.

## Line-by-line source and function walkthrough

### `pra.hpp`: shared definitions and input

- The include guard (`PRA_HPP`) prevents the header from being defined more
  than once in a translation unit. The standard headers provide console I/O,
  vectors, formatting, and strings.
- `EMPTY` is the frame-empty marker. `Algorithm` distinguishes FIFO, LRU, and
  Optimal. `Input` holds the reference sequence and frame count. `Result`
  holds the final frames and the hit/fault totals.
- `findIndex(values, target)` scans a vector from its first element to its
  last. It returns the matching position, or `-1` when there is no match.
- `printFrames(frames)` prints each occupied frame as a page number and each
  `EMPTY` slot as a dot, making the evolving memory state visible.
- `readInput(input)` reads and validates the three input parts. It returns
  `false` immediately on malformed or out-of-range input and `true` after the
  complete sequence has been read.
- `algorithmName(algorithm)` maps the enum to the name used in trace headings.

### `simulate`: one algorithm, reference by reference

`simulate(pages, frame_count, algorithm, show_trace)` is the core of all four
programs. Its statements follow this order:

1. Make `frame_count` empty frames and initialize the LRU timestamps to `-1`.
   Set the FIFO circular pointer, hit count, and fault count to zero.
2. Visit every page in input order. `findIndex` checks whether it is already
   resident; this is the hit test.
3. On a hit, increment `hits`. LRU also updates that frame's timestamp to the
   current step. FIFO and Optimal leave the other frames unchanged.
4. On a fault, increment `faults`.
   - FIFO writes into `next_index`, then advances it modulo the frame count.
   - LRU first searches for `EMPTY`. If none exists, it selects the frame with
     the smallest `last_used` timestamp.
   - Optimal first uses an empty frame. Otherwise it searches the remaining
     references for each resident page and replaces the page whose next use is
     farthest away; a page never used again is selected immediately.
5. If tracing is enabled, print the step, requested page, resulting frames,
   and `Hit` or `Fault`.
6. Return a `Result` containing the final frame vector and both totals.

### Output and launch functions

- `printStandaloneSummary` reports the final frames, raw hit/fault counts, and
  ratios for one algorithm. Each ratio is its count divided by the number of
  references.
- `printSummary` prints the same information in the combined program's
  comparison format.
- `runStandalone(algorithm)` reads input, invokes `simulate` once with tracing,
  prints the standalone summary, and returns a process status.
- `runAll()` reads input once, calls `simulate` for FIFO, LRU, and Optimal,
  then prints all three summaries.
- Each small `.cpp` file contains `main()`. `fifo.cpp`, `lru.cpp`, and
  `optimal.cpp` pass the matching enum to `runStandalone`; the combined file
  calls `runAll`. The return value becomes the program's exit status.

## Worked simulation

Use three frames and the reference sequence `1 2 3 4 1 2 5 1 2 3 4 5`.
`F` means fault and `H` means hit; each cell shows the frames after that
reference and its result.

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

The final totals are FIFO 3 hits/9 faults, LRU 2 hits/10 faults, and Optimal
5 hits/7 faults. Optimal can look ahead, so it achieves the fewest faults for
this known sequence.
