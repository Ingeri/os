#include <stdio.h>
#include <stdlib.h>

#define EMPTY -1

typedef struct {
    int *final_frames;
    int frame_count;
    int faults;
    int hits;
} SimResult;

static int find_index(const int *arr, int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    return -1;
}

static void print_frames(const int *frames, int f) {
    printf("[");
    for (int i = 0; i < f; i++) {
        if (frames[i] == EMPTY) {
            printf(" .");
        } else {
            printf(" %d", frames[i]);
        }
    }
    printf(" ]");
}

static int *copy_frames(const int *frames, int f) {
    int *copy = malloc((size_t)f * sizeof *copy);
    if (!copy) {
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < f; i++) {
        copy[i] = frames[i];
    }
    return copy;
}

SimResult simulate_fifo(const int *pages, int n, int f) {
    int *frames = malloc((size_t)f * sizeof *frames);
    if (!frames) {
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < f; i++) {
        frames[i] = EMPTY;
    }

    int next_idx = 0;
    int faults = 0;
    int hits = 0;

    printf("\n--- FIFO Trace ---\n");
    for (int step = 0; step < n; step++) {
        int p = pages[step];
        int is_hit = (find_index(frames, f, p) != -1);

        if (is_hit) {
            hits++;
        } else {
            faults++;
            frames[next_idx] = p;
            next_idx = (next_idx + 1) % f;
        }

        printf("Step %2d | Page %2d | ", step + 1, p);
        print_frames(frames, f);
        printf(" | %s\n", is_hit ? "Hit" : "Fault");
    }

    SimResult res = {
        .final_frames = copy_frames(frames, f),
        .frame_count = f,
        .faults = faults,
        .hits = hits
    };

    free(frames);
    return res;
}

SimResult simulate_lru(const int *pages, int n, int f) {
    int *frames = malloc((size_t)f * sizeof *frames);
    int *last_used = malloc((size_t)f * sizeof *last_used);
    if (!frames || !last_used) {
        perror("malloc failed");
        free(frames);
        free(last_used);
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < f; i++) {
        frames[i] = EMPTY;
        last_used[i] = -1;
    }

    int faults = 0;
    int hits = 0;

    printf("\n--- LRU Trace ---\n");
    for (int step = 0; step < n; step++) {
        int p = pages[step];
        int hit_idx = find_index(frames, f, p);
        int is_hit = (hit_idx != -1);

        if (is_hit) {
            hits++;
            last_used[hit_idx] = step;
        } else {
            faults++;
            int empty_idx = find_index(frames, f, EMPTY);

            if (empty_idx != -1) {
                frames[empty_idx] = p;
                last_used[empty_idx] = step;
            } else {
                int victim_idx = 0;
                for (int i = 1; i < f; i++) {
                    if (last_used[i] < last_used[victim_idx]) {
                        victim_idx = i;
                    }
                }
                frames[victim_idx] = p;
                last_used[victim_idx] = step;
            }
        }

        printf("Step %2d | Page %2d | ", step + 1, p);
        print_frames(frames, f);
        printf(" | %s\n", is_hit ? "Hit" : "Fault");
    }

    SimResult res = {
        .final_frames = copy_frames(frames, f),
        .frame_count = f,
        .faults = faults,
        .hits = hits
    };

    free(frames);
    free(last_used);
    return res;
}

SimResult simulate_optimal(const int *pages, int n, int f) {
    int *frames = malloc((size_t)f * sizeof *frames);
    if (!frames) {
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < f; i++) {
        frames[i] = EMPTY;
    }

    int faults = 0;
    int hits = 0;

    printf("\n--- Optimal Trace ---\n");
    for (int step = 0; step < n; step++) {
        int p = pages[step];
        int is_hit = (find_index(frames, f, p) != -1);

        if (is_hit) {
            hits++;
        } else {
            faults++;
            int empty_idx = find_index(frames, f, EMPTY);

            if (empty_idx != -1) {
                frames[empty_idx] = p;
            } else {
                int victim_idx = -1;
                int farthest_use = -1;

                for (int i = 0; i < f; i++) {
                    int next_use = n; // Sentinel: never referenced again
                    for (int j = step + 1; j < n; j++) {
                        if (pages[j] == frames[i]) {
                            next_use = j;
                            break;
                        }
                    }

                    if (next_use == n) {
                        victim_idx = i;
                        break;
                    }

                    if (next_use > farthest_use) {
                        farthest_use = next_use;
                        victim_idx = i;
                    }
                }

                frames[victim_idx] = p;
            }
        }

        printf("Step %2d | Page %2d | ", step + 1, p);
        print_frames(frames, f);
        printf(" | %s\n", is_hit ? "Hit" : "Fault");
    }

    SimResult res = {
        .final_frames = copy_frames(frames, f),
        .frame_count = f,
        .faults = faults,
        .hits = hits
    };

    free(frames);
    return res;
}

static void print_summary(const char *name, SimResult res, int total_refs) {
    double hit_ratio = (double)res.hits / total_refs;
    double fault_ratio = (double)res.faults / total_refs;

    printf("\n[%s]\n", name);
    printf("  Final Frames : ");
    print_frames(res.final_frames, res.frame_count);
    printf("\n");
    printf("  Hits         : %d / %d  (Hit Ratio  : %.3f / %.1f%%)\n",
           res.hits, total_refs, hit_ratio, hit_ratio * 100.0);
    printf("  Faults       : %d / %d  (Fault Ratio: %.3f / %.1f%%)\n",
           res.faults, total_refs, fault_ratio, fault_ratio * 100.0);
}

int main(void) {
    int n, f;

    printf("Enter number of page references: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Invalid number of references.\n");
        return 1;
    }

    printf("Enter number of frames: ");
    if (scanf("%d", &f) != 1 || f <= 0) {
        fprintf(stderr, "Invalid number of frames.\n");
        return 1;
    }

    int *pages = malloc((size_t)n * sizeof *pages);
    if (!pages) {
        perror("malloc failed");
        return 1;
    }

    printf("Enter %d page numbers: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &pages[i]) != 1) {
            fprintf(stderr, "Invalid page input at index %d.\n", i);
            free(pages);
            return 1;
        }
    }

    SimResult fifo_res = simulate_fifo(pages, n, f);
    SimResult lru_res = simulate_lru(pages, n, f);
    SimResult opt_res = simulate_optimal(pages, n, f);

    printf("\n================ FINAL RESULTS ================\n");
    print_summary("FIFO", fifo_res, n);
    print_summary("LRU", lru_res, n);
    print_summary("Optimal", opt_res, n);

    free(fifo_res.final_frames);
    free(lru_res.final_frames);
    free(opt_res.final_frames);
    free(pages);
    return 0;
}