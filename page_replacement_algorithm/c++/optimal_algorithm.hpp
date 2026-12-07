#ifndef OPTIMAL_ALGORITHM_HPP
#define OPTIMAL_ALGORITHM_HPP
inline Result simulateOptimal(const std::vector<int>& pages, int count, bool trace) {
    std::vector<int> frames(static_cast<std::size_t>(count), EMPTY);
    int hits = 0, faults = 0;
    if (trace) std::cout << "\n--- Optimal Trace ---\n";
    for (std::size_t step = 0; step < pages.size(); ++step) {
        const int page = pages[step]; const bool hit = findIndex(frames, page) != -1;
        if (hit) ++hits;
        else {
            ++faults; int target = findIndex(frames, EMPTY);
            if (target == -1) {
                int farthest = -1;
                for (int i = 0; i < count; ++i) {
                    int next = static_cast<int>(pages.size());
                    for (std::size_t j = step + 1; j < pages.size(); ++j) if (pages[j] == frames[i]) { next = static_cast<int>(j); break; }
                    if (next > farthest) { farthest = next; target = i; }
                    if (next == static_cast<int>(pages.size())) break;
                }
            }
            frames[target] = page;
        }
        if (trace) { std::cout << "Step " << std::setw(2) << step + 1 << " | Page " << std::setw(2) << page << " | "; printFrames(frames); std::cout << " | " << (hit ? "Hit" : "Fault") << '\n'; }
    }
    return {frames, hits, faults};
}
#endif
