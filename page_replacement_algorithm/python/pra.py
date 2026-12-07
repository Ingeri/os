import sys

from fifo_algorithm import simulate as simulate_fifo
from lru_algorithm import simulate as simulate_lru
from optimal_algorithm import simulate as simulate_optimal

EMPTY = -1


def read_input():
    tokens = sys.stdin.read().split()
    position = 0

    def read_integer():
        nonlocal position
        if position >= len(tokens):
            return None
        try:
            value = int(tokens[position])
        except ValueError:
            return None
        position += 1
        return value

    print("Enter number of page references: ", end="", flush=True)
    count = read_integer()
    if count is None or count <= 0:
        print("Invalid number of references.", file=sys.stderr)
        return None

    print("Enter number of frames: ", end="", flush=True)
    frame_count = read_integer()
    if frame_count is None or frame_count <= 0:
        print("Invalid number of frames.", file=sys.stderr)
        return None

    print(f"Enter {count} page numbers: ", end="", flush=True)
    pages = []
    for _ in range(count):
        page = read_integer()
        if page is None or page < 0:
            print("Invalid page input; page numbers must be non-negative integers.", file=sys.stderr)
            return None
        pages.append(page)
    return pages, frame_count


def find_index(values, target):
    for index, value in enumerate(values):
        if value == target:
            return index
    return -1


def print_frames(frames):
    contents = "".join(" ." if page == EMPTY else f" {page}" for page in frames)
    return f"[{contents} ]"


def simulate(pages, frame_count, algorithm, show_trace=True):
    name = "Optimal" if algorithm == "OPTIMAL" else algorithm
    if show_trace:
        print(f"\n--- {name} Trace ---")

    def show_step(step, page, frames, is_hit):
        if show_trace:
            print(f"Step {step + 1:2d} | Page {page:2d} | {print_frames(frames)} | "
                  f"{'Hit' if is_hit else 'Fault'}")

    policy = {
        "FIFO": simulate_fifo,
        "LRU": simulate_lru,
        "OPTIMAL": simulate_optimal,
    }[algorithm]
    return policy(pages, frame_count, show_step)


def print_standalone_summary(name, result, total):
    hit_ratio = result["hits"] / total
    fault_ratio = result["faults"] / total
    print(f"\n========== {name} RESULTS ==========")
    print(f"Final Frames : {print_frames(result['frames'])}")
    print(f"Hits         : {result['hits']}")
    print(f"Faults       : {result['faults']}")
    print(f"Hit Ratio    : {hit_ratio:.3f} ({hit_ratio * 100:.1f}%)")
    print(f"Fault Ratio  : {fault_ratio:.3f} ({fault_ratio * 100:.1f}%)")


def print_summary(name, result, total):
    hit_ratio = result["hits"] / total
    fault_ratio = result["faults"] / total
    print(f"\n[{name}]")
    print(f"  Final Frames : {print_frames(result['frames'])}")
    print(f"  Hits         : {result['hits']} / {total}  "
          f"(Hit Ratio  : {hit_ratio:.3f} / {hit_ratio * 100:.1f}%)")
    print(f"  Faults       : {result['faults']} / {total}  "
          f"(Fault Ratio: {fault_ratio:.3f} / {fault_ratio * 100:.1f}%)")


def run_standalone(algorithm):
    input_data = read_input()
    if input_data is None:
        return 1
    pages, frame_count = input_data
    result = simulate(pages, frame_count, algorithm)
    print_standalone_summary("Optimal" if algorithm == "OPTIMAL" else algorithm,
                             result, len(pages))
    return 0


def run_all():
    input_data = read_input()
    if input_data is None:
        return 1
    pages, frame_count = input_data
    fifo = simulate(pages, frame_count, "FIFO")
    lru = simulate(pages, frame_count, "LRU")
    optimal = simulate(pages, frame_count, "OPTIMAL")
    print("\n================ FINAL RESULTS ================")
    print_summary("FIFO", fifo, len(pages))
    print_summary("LRU", lru, len(pages))
    print_summary("Optimal", optimal, len(pages))
    return 0
