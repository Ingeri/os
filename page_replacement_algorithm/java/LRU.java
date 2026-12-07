public class LRU {
    static PageReplacement.Result simulate(int[] pages, int frameCount, boolean showTrace) {
        int[] frames = new int[frameCount], lastUsed = new int[frameCount];
        java.util.Arrays.fill(frames, -1);
        java.util.Arrays.fill(lastUsed, -1);
        int hits = 0, faults = 0;
        if (showTrace) System.out.println("\n--- LRU Trace ---");
        for (int step = 0; step < pages.length; step++) {
            int page = pages[step], index = -1;
            for (int i = 0; i < frameCount; i++) if (frames[i] == page) { index = i; break; }
            boolean hit = index != -1;
            if (hit) { hits++; lastUsed[index] = step; }
            else {
                faults++;
                int target = 0;
                for (int i = 0; i < frameCount; i++) {
                    if (frames[i] == -1) { target = i; break; }
                    if (lastUsed[i] < lastUsed[target]) target = i;
                }
                frames[target] = page; lastUsed[target] = step;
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
        System.exit(PageReplacement.runStandalone(PageReplacement.Algorithm.LRU));
    }
}
