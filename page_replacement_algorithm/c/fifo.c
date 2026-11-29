#include <stdio.h>
#include <stdlib.h>

#define EMPTY -1

// Function to find a page in memory frames
int find_index(const int *arr, int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    return -1;
}

// Function to display memory frames
void print_frames(const int *frames, int f) {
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

int main(void) {
    int n, f;

    // Get number of page references
    printf("Enter number of page references: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number of references.\n");
        return 1;
    }

    // Get number of memory frames
    printf("Enter number of frames: ");
    if (scanf("%d", &f) != 1 || f <= 0) {
        printf("Invalid number of frames.\n");
        return 1;
    }

    // Allocate memory for page references
    int *pages = malloc((size_t)n * sizeof *pages);

    if (!pages) {
        perror("Memory allocation failed");
        return 1;
    }

    // Get page reference string
    printf("Enter %d page numbers: ", n);

    for (int i = 0; i < n; i++) {
        if (scanf("%d", &pages[i]) != 1) {
            printf("Invalid page input.\n");
            free(pages);
            return 1;
        }
    }

    // Allocate memory frames
    int *frames = malloc((size_t)f * sizeof *frames);

    if (!frames) {
        perror("Memory allocation failed");
        free(pages);
        return 1;
    }

    // Initialize all frames as empty
    for (int i = 0; i < f; i++) {
        frames[i] = EMPTY;
    }

    int next_idx = 0;
    int faults = 0;
    int hits = 0;

    printf("\n========== FIFO PAGE REPLACEMENT ==========\n");

    // Process each page reference
    for (int step = 0; step < n; step++) {

        int p = pages[step];

        // Check whether page exists in memory
        int is_hit = (find_index(frames, f, p) != -1);

        if (is_hit) {

            // Page already exists
            hits++;

        } else {

            // Page does not exist
            faults++;

            // Replace the next frame
            frames[next_idx] = p;

            // Move to the next frame circularly
            next_idx = (next_idx + 1) % f;
        }

        // Display current step
        printf("Step %2d | Page %2d | ", step + 1, p);

        print_frames(frames, f);

        printf(" | %s\n", is_hit ? "Hit" : "Fault");
    }

    // Calculate ratios
    double hit_ratio = (double)hits / n;
    double fault_ratio = (double)faults / n;

    // Display final results
    printf("\n========== FIFO RESULTS ==========\n");

    printf("Final Frames : ");
    print_frames(frames, f);

    printf("\nHits         : %d\n", hits);
    printf("Faults       : %d\n", faults);

    printf("Hit Ratio    : %.3f (%.1f%%)\n",
           hit_ratio, hit_ratio * 100);

    printf("Fault Ratio  : %.3f (%.1f%%)\n",
           fault_ratio, fault_ratio * 100);

    // Release allocated memory
    free(pages);
    free(frames);

    return 0;
}