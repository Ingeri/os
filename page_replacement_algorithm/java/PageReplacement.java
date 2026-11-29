import java.util.Scanner;

public final class PageReplacement {
    private static final int EMPTY = -1;

    enum Algorithm { FIFO, LRU, OPTIMAL }

    static final class Input {
        final int[] pages;
        final int frameCount;

        Input(int[] pages, int frameCount) {
            this.pages = pages;
            this.frameCount = frameCount;
        }
    }

    static final class Result {
        final int[] frames;
        final int hits;
        final int faults;

        Result(int[] frames, int hits, int faults) {
            this.frames = frames;
            this.hits = hits;
            this.faults = faults;
        }
    }

    private PageReplacement() {}

    private static int readPositive(Scanner scanner, String prompt, String error) {
        System.out.print(prompt);
        if (!scanner.hasNextInt()) {
            System.err.println(error);
            return -1;
        }
        int value = scanner.nextInt();
        if (value <= 0) {
            System.err.println(error);
            return -1;
        }
        return value;
    }

    static Input readInput() {
        Scanner scanner = new Scanner(System.in);
        int count = readPositive(scanner, "Enter number of page references: ",
                "Invalid number of references.");
        if (count < 0) return null;
        int frameCount = readPositive(scanner, "Enter number of frames: ",
                "Invalid number of frames.");
        if (frameCount < 0) return null;

        int[] pages = new int[count];
        System.out.print("Enter " + count + " page numbers: ");
        for (int i = 0; i < count; i++) {
            if (!scanner.hasNextInt() || (pages[i] = scanner.nextInt()) < 0) {
                System.err.println("Invalid page input; page numbers must be non-negative integers.");
                return null;
            }
        }
        return new Input(pages, frameCount);
    }

    private static int findIndex(int[] values, int target) {
        for (int i = 0; i < values.length; i++) {
            if (values[i] == target) return i;
        }
        return -1;
    }

    private static void printFrames(int[] frames) {
        System.out.print("[");
        for (int page : frames) {
            if (page == EMPTY) System.out.print(" .");
            else System.out.print(" " + page);
        }
        System.out.print(" ]");
    }

    private static String algorithmName(Algorithm algorithm) {
        if (algorithm == Algorithm.OPTIMAL) return "Optimal";
        return algorithm.toString();
    }

    private static Result simulate(int[] pages, int frameCount, Algorithm algorithm,
                                   boolean showTrace) {
        int[] frames = new int[frameCount];
        int[] lastUsed = new int[frameCount];
        java.util.Arrays.fill(frames, EMPTY);
        java.util.Arrays.fill(lastUsed, -1);
        int nextIndex = 0, hits = 0, faults = 0;

        if (showTrace) System.out.println("\n--- " + algorithmName(algorithm) + " Trace ---");
        for (int step = 0; step < pages.length; step++) {
            int page = pages[step];
            int hitIndex = findIndex(frames, page);
            boolean isHit = hitIndex != -1;

            if (isHit) {
                hits++;
                if (algorithm == Algorithm.LRU) lastUsed[hitIndex] = step;
            } else {
                faults++;
                int target;
                if (algorithm == Algorithm.FIFO) {
                    target = nextIndex;
                    nextIndex = (nextIndex + 1) % frameCount;
                } else {
                    target = findIndex(frames, EMPTY);
                    if (target == -1 && algorithm == Algorithm.LRU) {
                        target = 0;
                        for (int i = 1; i < frameCount; i++) {
                            if (lastUsed[i] < lastUsed[target]) target = i;
                        }
                    } else if (target == -1) {
                        int farthestUse = -1;
                        for (int i = 0; i < frameCount; i++) {
                            int nextUse = pages.length;
                            for (int j = step + 1; j < pages.length; j++) {
                                if (pages[j] == frames[i]) {
                                    nextUse = j;
                                    break;
                                }
                            }
                            if (nextUse == pages.length) {
                                target = i;
                                break;
                            }
                            if (nextUse > farthestUse) {
                                farthestUse = nextUse;
                                target = i;
                            }
                        }
                    }
                }
                frames[target] = page;
                if (algorithm == Algorithm.LRU) lastUsed[target] = step;
            }

            if (showTrace) {
                System.out.printf("Step %2d | Page %2d | ", step + 1, page);
                printFrames(frames);
                System.out.println(" | " + (isHit ? "Hit" : "Fault"));
            }
        }
        return new Result(frames, hits, faults);
    }

    private static void printStandaloneSummary(String name, Result result, int total) {
        double hitRatio = (double) result.hits / total;
        double faultRatio = (double) result.faults / total;
        System.out.println("\n========== " + name + " RESULTS ==========");
        System.out.print("Final Frames : ");
        printFrames(result.frames);
        System.out.printf("%nHits         : %d%nFaults       : %d%n", result.hits, result.faults);
        System.out.printf("Hit Ratio    : %.3f (%.1f%%)%n", hitRatio, hitRatio * 100);
        System.out.printf("Fault Ratio  : %.3f (%.1f%%)%n", faultRatio, faultRatio * 100);
    }

    private static void printSummary(String name, Result result, int total) {
        double hitRatio = (double) result.hits / total;
        double faultRatio = (double) result.faults / total;
        System.out.println("\n[" + name + "]");
        System.out.print("  Final Frames : ");
        printFrames(result.frames);
        System.out.printf("%n  Hits         : %d / %d  (Hit Ratio  : %.3f / %.1f%%)%n",
                result.hits, total, hitRatio, hitRatio * 100);
        System.out.printf("  Faults       : %d / %d  (Fault Ratio: %.3f / %.1f%%)%n",
                result.faults, total, faultRatio, faultRatio * 100);
    }

    static int runStandalone(Algorithm algorithm) {
        Input input = readInput();
        if (input == null) return 1;
        Result result = simulate(input.pages, input.frameCount, algorithm, true);
        printStandaloneSummary(algorithmName(algorithm), result, input.pages.length);
        return 0;
    }

    static int runAll() {
        Input input = readInput();
        if (input == null) return 1;
        Result fifo = simulate(input.pages, input.frameCount, Algorithm.FIFO, true);
        Result lru = simulate(input.pages, input.frameCount, Algorithm.LRU, true);
        Result optimal = simulate(input.pages, input.frameCount, Algorithm.OPTIMAL, true);
        System.out.println("\n================ FINAL RESULTS ================");
        printSummary("FIFO", fifo, input.pages.length);
        printSummary("LRU", lru, input.pages.length);
        printSummary("Optimal", optimal, input.pages.length);
        return 0;
    }
}
