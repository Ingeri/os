# Page Replacement Simulators (JavaScript)

This folder provides three standalone page replacement programs and a combined
program which runs FIFO, LRU, and Optimal on the same input.

| Program | Algorithm |
| --- | --- |
| `fifo.js` | First-In, First-Out (FIFO) |
| `lru.js` | Least Recently Used (LRU) |
| `optimal.js` | Optimal future-use replacement |
| `page_replacement.js` | Runs and compares all three |

`pra.js` handles shared input and output. The policy implementations live in
`fifo_algorithm.js`, `lru_algorithm.js`, and `optimal_algorithm.js`; the
entrypoint files choose a policy and pass the exit status back to Node.js.

## Run

Use Node.js:

```bash
node fifo.js
node lru.js
node optimal.js
node page_replacement.js
```

The program reads from standard input: reference count, frame count, then the
page sequence. Example:

```bash
printf '12\n3\n1 2 3 4 1 2 5 1 2 3 4 5\n' | node page_replacement.js
```

Counts and frame counts must be positive integers. Page numbers must be
non-negative integers because `-1` is the internal empty-frame marker.

## Line-by-line source and function walkthrough

### `pra.js`: reading, state, and display

- `"use strict"` enables JavaScript's strict mode. `fs.readFileSync(0, "utf8")`
  reads all piped or redirected input. `EMPTY` is the unused-frame marker.
- `readInput()` splits input on whitespace and uses its local `readInteger`
  function to validate each token as a safe integer. It prints the prompts,
  checks positive counts and non-negative pages, and returns `{ pages,
  frameCount }` or `null` after an error.
- `findIndex(values, target)` uses `indexOf` to return a frame index or `-1`.
- `printFrames(frames)` converts empty slots to dots, then returns one
  human-readable bracketed frame string.

### `simulate`: hit, fault, and replacement logic

1. Create an array of empty frames and an array of last-use steps. Set the FIFO
   pointer and hit/fault counters to zero.
2. For each reference, use `findIndex` to determine whether the page is already
   loaded.
3. If loaded, increment hits; LRU also records the current step in `lastUsed`.
4. If absent, increment faults. FIFO replaces `nextIndex` and advances it with
   modulo arithmetic. LRU uses the first empty slot or chooses the smallest
   last-use step. Optimal uses an empty slot or searches the remaining
   references for each resident page and chooses the farthest next use.
5. When `showTrace` is true, format and print the step number, page, frame
   contents, and hit/fault result.
6. Return `{ frames, hits, faults }` for reporting.

`printStandaloneSummary` formats the totals and ratios for one algorithm;
`printSummary` formats the combined comparison. `runStandalone(algorithm)`
reads input, simulates the requested policy, and returns status `0` or `1`.
`runAll()` runs the three policies in order and prints their summaries.

### Entrypoint files

Each one-line launcher calls a shared function: `fifo.js` uses `"FIFO"`,
`lru.js` uses `"LRU"`, and `optimal.js` uses `"OPTIMAL"`. The combined
`page_replacement.js` calls `runAll()`. Assigning the returned status to
`process.exitCode` communicates invalid input to the shell.

## Worked simulation

For three frames and references `1 2 3 4 1 2 5 1 2 3 4 5`, each table entry
shows the frames after the page is processed. `F` means fault and `H` means
hit.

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
5 hits/7 faults. For each policy, divide its hit or fault count by 12 to get
the corresponding ratio.
