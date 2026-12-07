public class Optimal {
    static PageReplacement.Result simulate(int[] pages, int frameCount, boolean showTrace) {
        int[] frames = new int[frameCount];
        java.util.Arrays.fill(frames, -1);
        int hits = 0, faults = 0;
        if (showTrace) System.out.println("\n--- Optimal Trace ---");
        for (int step = 0; step < pages.length; step++) {
            int page = pages[step];
            boolean hit = false;
            for (int frame : frames) if (frame == page) { hit = true; break; }
            if (hit) hits++;
            else {
                faults++;
                int target = -1;
                for (int i = 0; i < frameCount; i++) if (frames[i] == -1) { target = i; break; }
                if (target == -1) {
                    int farthest = -1;
                    for (int i = 0; i < frameCount; i++) {
                        int next = pages.length;
                        for (int j = step + 1; j < pages.length; j++) if (pages[j] == frames[i]) { next = j; break; }
                        if (next > farthest) { farthest = next; target = i; }
                        if (next == pages.length) break;
                    }
                }
                frames[target] = page;
            }
            if (showTrace) {
                System.out.printf("Step %2d | Page %2d | ", step + 1, page);
                PageReplacement.printFrames(frames);
                System.out.println(" | " + (hit ? "Hit" : "Fault"));
            }
        }
        return new PageReplacement.Result(frames, hits, faults);
    }

    public static void main(String[] args) {
        System.exit(PageReplacement.runStandalone(PageReplacement.Algorithm.OPTIMAL));
    }
}
