# Page Replacement Simulators (Python)

This folder contains individual FIFO, LRU, and Optimal simulators and a
combined program that compares all three policies.

| Program | Algorithm |
| --- | --- |
| `fifo.py` | First-In, First-Out (FIFO) |
| `lru.py` | Least Recently Used (LRU) |
| `optimal.py` | Optimal future-use replacement |
| `page_replacement.py` | Runs and compares all three |

`pra.py` contains shared input, trace display, and output functions. The policy
implementations live in `fifo_algorithm.py`, `lru_algorithm.py`, and
`optimal_algorithm.py`; the runner imports and calls the selected policy.

## Run

Use Python 3 from this directory:

```bash
python3 fifo.py
python3 lru.py
python3 optimal.py
python3 page_replacement.py
```

The program reads the number of page references, frame count, and page
sequence from standard input. Example:

```bash
printf '12\n3\n1 2 3 4 1 2 5 1 2 3 4 5\n' | python3 page_replacement.py
```

Both counts must be positive. Page numbers must be non-negative because `-1`
is used to represent an empty frame.

## Line-by-line source and function walkthrough

### `pra.py`: shared input and display helpers

- `EMPTY = -1` is the frame-empty marker. `read_input()` reads standard input
  into whitespace-separated tokens; its nested `read_integer()` converts the
  next token to an integer or reports that it is invalid.
- `read_input()` prompts for the reference count and frame count, validates
  both, reads the requested number of non-negative page values, then returns
  `(pages, frame_count)`. It returns `None` when input is incomplete or invalid.
- `find_index(values, target)` scans a list and returns the first matching
  index, or `-1` if no element matches.
- `print_frames(frames)` joins the frame values into a bracketed display,
  translating the `EMPTY` marker into a dot.

### Policy implementation files

Each policy file has its own `simulate(pages, frame_count, on_step)` function.
The runner passes a callback for trace display. Their replacement rules are:

1. Make lists for empty frames and LRU last-use steps. Initialize the FIFO
   circular index and both totals to zero.
2. Visit each page with its zero-based `step`. `find_index` checks if it is in
   a frame; a found page is a hit, otherwise the request is a fault.
3. On a hit, increase `hits`. LRU updates the page's timestamp to `step`.
4. On a fault, increase `faults`. FIFO overwrites its next circular frame.
   LRU fills an empty frame or overwrites the frame with the smallest timestamp.
   Optimal fills an empty frame or looks ahead through `pages` to find the
   resident page used furthest in the future; a page with no later use is
   replaced first.
5. If trace output is enabled, print the 1-based step, requested page, frames,
   and `Hit`/`Fault`.
6. Return a dictionary containing `"frames"`, `"hits"`, and `"faults"`.

`print_standalone_summary` prints one result and the two ratios.
`print_summary` prints the equivalent combined comparison.
`run_standalone(algorithm)` reads input, runs one policy, and returns a shell
status. `run_all()` runs FIFO, LRU, and Optimal and prints all summaries.

### Launcher scripts

`fifo.py`, `lru.py`, and `optimal.py` import `run_standalone` and pass their
algorithm name. `page_replacement.py` imports `run_all`. The runner dispatches
to the matching policy module. `SystemExit` uses the
returned status as the script's exit code, so invalid input is visible to
shell scripts.

## Worked simulation

With three frames and the reference string `1 2 3 4 1 2 5 1 2 3 4 5`, the
states and outcomes are:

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

`F` is a fault and `H` is a hit. FIFO ends with 3 hits/9 faults, LRU with
2 hits/10 faults, and Optimal with 5 hits/7 faults. Divide each total by 12
for its ratio.
