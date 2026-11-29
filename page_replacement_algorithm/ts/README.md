# Page Replacement Simulators (TypeScript)

This folder contains standalone FIFO, LRU, and Optimal simulators and one
combined comparison program.

| Program | Algorithm |
| --- | --- |
| `fifo.ts` | First-In, First-Out (FIFO) |
| `lru.ts` | Least Recently Used (LRU) |
| `optimal.ts` | Optimal future-use replacement |
| `page_replacement.ts` | Runs and compares all three |

`pra.ts` contains the typed shared implementation. Each launcher calls the
appropriate function from that module.

## Run

Node.js 22.18 or newer can run TypeScript source using Node's built-in type
stripping, without a separate build step:

```bash
node fifo.ts
node lru.ts
node optimal.ts
node page_replacement.ts
```

Example input:

```bash
printf '12\n3\n1 2 3 4 1 2 5 1 2 3 4 5\n' | node page_replacement.ts
```

The first number is the positive reference count, the second is the positive
frame count, followed by that many non-negative page numbers. `-1` is reserved
to mark an empty frame.

## Line-by-line source and function walkthrough

### `pra.ts`: types, input, and display

- The declarations for `require`, `process`, and `module` describe the small
  Node.js APIs used here, keeping the files executable without adding a
  dependency manifest. `EMPTY` is the empty-frame marker.
- `Algorithm` restricts the policy argument to `"FIFO"`, `"LRU"`, or
  `"OPTIMAL"`. `Input` and `Result` describe the values returned by input
  parsing and simulation.
- `readInput()` reads stdin, splits it into tokens, and uses `readInteger()` to
  reject malformed or unsafe integer values. It validates counts and pages,
  and returns a typed `Input` or `null`.
- `findIndex(values, target)` returns the first matching index from `indexOf`,
  or `-1`. `printFrames(frames)` turns the array into a display string and
  renders empty slots as dots.

### `simulate`: the algorithm loop

`simulate(pages, frameCount, algorithm, showTrace)` runs one policy:

1. Allocate fixed-length frame and last-use arrays and fill them with their
   initial values. Initialize the FIFO replacement pointer and hit/fault totals.
2. Loop through the page references. The result of `findIndex` determines a
   hit (`hitIndex !== -1`) or fault.
3. A hit increments `hits`; LRU updates the corresponding timestamp.
4. A fault increments `faults`. FIFO uses and advances its circular pointer.
   LRU picks an empty frame or the smallest last-use timestamp. Optimal picks
   an empty frame or scans all later references to evict the frame whose page
   is used furthest away (preferring a page never referenced again).
5. When tracing is enabled, print the step, page, rendered frames, and outcome.
   The function returns a typed `Result` with the final state and counts.

`printStandaloneSummary` and `printSummary` format standalone and comparison
results. `runStandalone` reads input, simulates a selected policy, and returns
an exit status. `runAll` runs each algorithm on the same input sequence.

### Launcher files

`fifo.ts`, `lru.ts`, and `optimal.ts` pass their literal algorithm name to
`runStandalone`; `page_replacement.ts` calls `runAll`. Each assigns the return
value to `process.exitCode`. These small launchers contain no replacement
logic; all policy behavior is in `simulate`.

## Worked simulation

Use 3 frames and references `1 2 3 4 1 2 5 1 2 3 4 5`. A cell shows the frame
state after the reference; `F` means fault and `H` means hit.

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

Totals: FIFO 3 hits/9 faults, LRU 2 hits/10 faults, and Optimal 5 hits/7
faults. The ratios are the respective hit or fault count divided by 12.
