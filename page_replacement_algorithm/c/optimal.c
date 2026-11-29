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

    int faults = 0;
    int hits = 0;

    printf("\n========== OPTIMAL PAGE REPLACEMENT ==========\n");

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

            // Find an empty frame
            int empty_idx = find_index(frames, f, EMPTY);

            if (empty_idx != -1) {

                // Insert page into empty frame
                frames[empty_idx] = p;

            } else {

                // Find the page used furthest in the future
                int victim_idx = -1;
                int farthest_use = -1;

                for (int i = 0; i < f; i++) {

                    // Assume page will never be used again
                    int next_use = n;

                    // Search future page references
                    for (int j = step + 1; j < n; j++) {

                        if (pages[j] == frames[i]) {
                            next_use = j;
                            break;
                        }
                    }

                    // If page is never used again, replace it
                    if (next_use == n) {
                        victim_idx = i;
                        break;
                    }

                    // Otherwise, select the page used furthest away
                    if (next_use > farthest_use) {
                        farthest_use = next_use;
                        victim_idx = i;
                    }
                }

                // Replace selected page
                frames[victim_idx] = p;
            }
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
    printf("\n========== OPTIMAL RESULTS ==========\n");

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