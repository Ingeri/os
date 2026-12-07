public class FIFO {
    static PageReplacement.Result simulate(int[] pages, int frameCount, boolean showTrace) {
        int[] frames = new int[frameCount];
        java.util.Arrays.fill(frames, -1);
        int next = 0, hits = 0, faults = 0;
        if (showTrace) System.out.println("\n--- FIFO Trace ---");
        for (int step = 0; step < pages.length; step++) {
            int page = pages[step];
            boolean hit = false;
            for (int frame : frames) if (frame == page) { hit = true; break; }
            if (hit) hits++;
            else { faults++; frames[next] = page; next = (next + 1) % frameCount; }
            if (showTrace) {
                System.out.printf("Step %2d | Page %2d | ", step + 1, page);
                PageReplacement.printFrames(frames);
                System.out.println(" | " + (hit ? "Hit" : "Fault"));
            }
        }
        return new PageReplacement.Result(frames, hits, faults);
    }

    public static void main(String[] args) {
        System.exit(PageReplacement.runStandalone(PageReplacement.Algorithm.FIFO));
    }
}
