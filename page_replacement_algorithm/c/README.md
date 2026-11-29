# Page Replacement Algorithm Simulator

This project contains C programs that simulate how operating systems manage a fixed number of memory frames when processing a sequence of page references.

The project implements:

- **FIFO** (First-In, First-Out)
- **LRU** (Least Recently Used)
- **Optimal** (replace the page used furthest in the future)

It also provides a combined program that runs all three algorithms against the same input and prints a comparison.

## Project Files

| File | Purpose |
| --- | --- |
| `fifo.c` | Standalone FIFO simulation |
| `lru.c` | Standalone LRU simulation |
| `optimal.c` | Standalone Optimal simulation |
| `page_replacement.c` | Runs FIFO, LRU, and Optimal in sequence |
| `test_cases.txt` | Example input sets |
| `fifo`, `lru`, `optimal`, `page_replacement` | Existing compiled executables |

## Key Concepts

### Page reference

A page reference is a page number requested by a process. For example, `1 2 3` means that pages 1, 2, and 3 are requested in that order.

### Frame

A frame is one slot in simulated memory. The frame count is entered by the user.

### Hit

A hit occurs when the requested page is already in a frame. No replacement is needed.

### Page fault

A fault occurs when the requested page is not in memory. An empty frame is used if one is available; otherwise, the algorithm selects a page to evict.

### Hit and fault ratios

For `n` page references:

```text
hit ratio   = hits / n
fault ratio = faults / n
```

Because every reference is either a hit or a fault, the two ratios add to `1.0`.

## Building and Running

Compile each program separately:

```bash
gcc -std=c11 -Wall -Wextra -pedantic fifo.c -o fifo
gcc -std=c11 -Wall -Wextra -pedantic lru.c -o lru
gcc -std=c11 -Wall -Wextra -pedantic optimal.c -o optimal
gcc -std=c11 -Wall -Wextra -pedantic page_replacement.c -o page_replacement
```

Run a standalone simulator:

```bash
./fifo
```

Or run the combined comparison:

```bash
./page_replacement
```

Enter input in this order:

```text
number of references
number of frames
page-reference sequence
```

Example:

```text
12
3
1 2 3 4 1 2 5 1 2 3 4 5
```

## Shared Source Structure

The standalone programs share these first elements:

- `#include <stdio.h>`: Provides `printf`, `scanf`, `perror`, and `fprintf`.
- `#include <stdlib.h>`: Provides `malloc`, `free`, and `EXIT_FAILURE`.
- `EMPTY -1`: Marks a frame that has not yet been filled.
- `find_index(...)`: Searches an array for a value and returns its index, or `-1` if absent.
- `print_frames(...)`: Prints one memory state using `.` for an empty frame.

## FIFO

FIFO replaces the page that entered memory first. It uses `next_idx` as a circular replacement pointer.

### FIFO functions

#### `find_index`

Located in `fifo.c:7`.

```c
for (int i = 0; i < size; i++)
```

This loops from the first array element to the last. When `arr[i] == target`, it returns `i`. If no match exists, it returns `-1`.

#### `print_frames`

Located in `fifo.c:17`.

The function prints `[` followed by each frame. Empty frames are displayed as `.`, while occupied frames are displayed as numbers. It finishes with `]`.

#### `main`

Located in `fifo.c:29`.

The FIFO program proceeds as follows:

1. Declares `n` for reference count and `f` for frame count.
2. Reads `n` and rejects zero or negative values.
3. Reads `f` and rejects zero or negative values.
4. Allocates `n` integers for the page sequence.
5. Reads each page into `pages`.
6. Allocates `f` integers for memory frames.
7. Sets every frame to `EMPTY`.
8. Initializes `next_idx` to frame `0`.
9. Processes every reference in one loop.
10. Searches the frames to determine whether the page is a hit or fault.
11. On a hit, increments `hits`.
12. On a fault, increments `faults`, installs the page at `next_idx`, and advances the pointer circularly.
13. Prints the step number, requested page, frame contents, and Hit/Fault result.
14. Divides hit and fault totals by `n` to produce ratios.
15. Frees `pages` and `frames`.

### FIFO example simulation

Input:

```text
n = 12
f = 3
pages = 1 2 3 4 1 2 5 1 2 3 4 5
```

| Step | Page | Frames after request | Result |
| ---: | ---: | :--- | :--- |
| 1 | 1 | `[1 . .]` | Fault |
| 2 | 2 | `[1 2 .]` | Fault |
| 3 | 3 | `[1 2 3]` | Fault |
| 4 | 4 | `[4 2 3]` | Fault: 1 enters first |
| 5 | 1 | `[4 1 3]` | Fault: 2 was replaced first |
| 6 | 2 | `[4 1 2]` | Fault: 3 was replaced first |
| 7 | 5 | `[5 1 2]` | Fault: 4 was replaced first |
| 8 | 1 | `[5 1 2]` | Hit |
| 9 | 2 | `[5 1 2]` | Hit |
| 10 | 3 | `[5 3 2]` | Fault: replace 1 |
| 11 | 4 | `[5 3 4]` | Fault: replace 2 |
| 12 | 5 | `[5 3 4]` | Hit |

Final output: 3 hits and 9 faults. Hit ratio is `0.250`; fault ratio is `0.750`.

## LRU

LRU replaces the page that has gone unused for the longest time.

The `last_used` array stores an index in the page-reference sequence for each frame. Every hit or new insertion updates that frame's last-used value.

### LRU functions

#### `find_index`

Located in `lru.c:7`.

It is used for both finding a page and finding an empty frame. It accepts `EMPTY` as the target when searching for unused memory.

#### `print_frames`

Located in `lru.c:17`.

It displays the current frame contents in the same format as the FIFO program.

#### `main`

Located in `lru.c:29`.

1. Validates and reads `n` and `f`.
2. Allocates `pages`, `frames`, and `last_used`.
3. Initializes every frame to `EMPTY` and every timestamp to `-1`.
4. Reads the page sequence.
5. For each reference:
   - `find_index` determines whether the page is present.
   - A hit increments `hits` and updates `last_used[hit_idx] = step`.
   - A fault increments `faults`.
   - An empty frame is used without eviction when one exists.
   - Otherwise, frame `0` begins as the victim candidate.
   - Every later frame with a smaller `last_used` value replaces it as the victim.
   - The victim frame receives the new page and the current step is recorded.
6. The frame state and Hit/Fault result are printed.
7. Hit and fault ratios are calculated.
8. All three arrays are released.

### LRU example simulation

Input:

```text
pages = 1 2 3 4 1 2 5 1 2 3 4 5
frames = 3
```

| Step | Page | Frames after request | Result |
| ---: | ---: | :--- | :--- |
| 1 | 1 | `[1 . .]` | Fault |
| 2 | 2 | `[1 2 .]` | Fault |
| 3 | 3 | `[1 2 3]` | Fault |
| 4 | 4 | `[4 2 3]` | Fault: replace least recent, 1 |
| 5 | 1 | `[4 1 3]` | Fault: replace least recent, 2 |
| 6 | 2 | `[4 1 2]` | Fault: replace least recent, 3 |
| 7 | 5 | `[5 1 2]` | Fault: replace least recent, 4 |
| 8 | 1 | `[5 1 2]` | Hit |
| 9 | 2 | `[5 1 2]` | Hit |
| 10 | 3 | `[3 1 2]` | Fault: replace least recent, 5 |
| 11 | 4 | `[3 4 2]` | Fault: replace least recent, 1 |
| 12 | 5 | `[3 4 5]` | Fault: replace least recent, 2 |

Final output: 2 hits and 10 faults. Hit ratio is `0.167`; fault ratio is `0.833`.

## Optimal

Optimal replacement looks ahead in the entire reference sequence and evicts the page whose next use is farthest away. A page with no future use is the first choice.

### Optimal functions

#### `find_index`

Located in `optimal.c:7`.

It checks frame membership and searches for an empty frame.

#### `print_frames`

Located in `optimal.c:17`.

It prints a memory state with `.` for unused frames.

#### `main`

Located in `optimal.c:29`.

1. Reads and validates `n` and `f`.
2. Allocates and initializes `pages` and `frames`.
3. Processes each reference.
4. On a hit, increments `hits`.
5. On a fault:
   - Uses an empty frame if available.
   - Otherwise, examines every occupied frame.
   - For each frame, searches from `step + 1` until the page appears again.
   - A page not found in the remaining sequence is marked `next_use = n` and wins immediately.
   - Otherwise, the page with the largest future index is selected.
   - `frames[victim_idx]` is replaced.
6. Prints each step and result.
7. Calculates and prints ratios.
8. Frees allocated memory.

### Optimal example simulation

Input:

```text
pages = 1 2 3 4 1 2 5 1 2 3 4 5
frames = 3
```

| Step | Page | Frames after request | Result |
| ---: | ---: | :--- | :--- |
| 1 | 1 | `[1 . .]` | Fault |
| 2 | 2 | `[1 2 .]` | Fault |
| 3 | 3 | `[1 2 3]` | Fault |
| 4 | 4 | `[1 2 4]` | Fault: replace 3; next use is farthest |
| 5 | 1 | `[1 2 4]` | Hit |
| 6 | 2 | `[1 2 4]` | Hit |
| 7 | 5 | `[1 2 5]` | Fault: replace 4 |
| 8 | 1 | `[1 2 5]` | Hit |
| 9 | 2 | `[1 2 5]` | Hit |
| 10 | 3 | `[3 2 5]` | Fault: replace 1 |
| 11 | 4 | `[4 2 5]` | Fault: replace 3 |
| 12 | 5 | `[4 2 5]` | Hit |

Final output: 5 hits and 7 faults. Hit ratio is `0.417`; fault ratio is `0.583`.

## Combined Simulator

`page_replacement.c` stores all algorithm results in `SimResult`.

### `SimResult`

Located in `page_replacement.c:6`.

```c
typedef struct {
    int *final_frames;
    int frame_count;
    int faults;
    int hits;
} SimResult;
```

- `final_frames`: Copy of the algorithm's final frame contents
- `frame_count`: Number of frames
- `faults`: Final page-fault count
- `hits`: Final hit count

### `find_index`

Located in `page_replacement.c:13`.

It is used by all three combined simulations. It is static because it is only needed inside this source file.

### `print_frames`

Located in `page_replacement.c:22`.

It prints a frame array and can be reused by all trace and summary output.

### `copy_frames`

Located in `page_replacement.c:34`.

It allocates a separate array of `f` integers and copies each frame. This prevents the final result from referring to memory that is freed when a simulation finishes.

### `simulate_fifo`

Located in `page_replacement.c:46`.

It allocates and initializes frames, processes the references using the FIFO rule, prints a trace, creates a `SimResult`, frees temporary memory, and returns the copied final state.

### `simulate_lru`

Located in `page_replacement.c:90`.

It allocates frames and last-used timestamps, processes hits and faults using the LRU rule, prints a trace, creates a `SimResult`, and frees temporary memory.

### `simulate_optimal`

Located in `page_replacement.c:153`.

It allocates frames, processes hits and faults using future-reference lookup, prints a trace, creates a `SimResult`, and frees temporary memory.

### `print_summary`

Located in `page_replacement.c:224`.

It prints the algorithm name, final frames, hit count and ratio, and fault count and ratio.

### Combined `main`

Located in `page_replacement.c:238`.

It reads input, calls `simulate_fifo`, `simulate_lru`, and `simulate_optimal`, prints all summaries, and frees every allocated final-frame copy and the page array.

## Combined Example Output

Using `n = 12`, `f = 3`, and `1 2 3 4 1 2 5 1 2 3 4 5`:

```text
FIFO:    9 faults, 3 hits,  final frames [5 3 4]
LRU:     10 faults, 2 hits,  final frames [3 4 5]
Optimal: 7 faults, 5 hits,  final frames [4 2 5]
```

This example shows why Optimal is the lower bound for faults: it knows the complete future reference sequence.

## Test Cases

The file `test_cases.txt` contains ten examples. Each example is stored as three lines:

1. Number of page references
2. Number of frames
3. Page-reference sequence

Example:

```text
12
3
1 2 3 4 1 2 5 1 2 3 4 5
```

To test it:

```bash
./page_replacement < <(sed -n '1,3p' test_cases.txt)
```

Or enter the three values interactively.

## Complexity

Let `n` be the number of references and `f` be the number of frames.

| Algorithm | Time per full run | Extra memory |
| --- | --- | --- |
| FIFO | `O(n * f)` | `O(n + f)` |
| LRU | `O(n * f)` | `O(n + f)` |
| Optimal | `O(n * f * n)` in the naive future search | `O(n + f)` |

In all implementations, `find_index` and replacement searches contribute the `O(f)` factor. Optimal additionally scans the remaining reference sequence for every occupied frame on each fault.