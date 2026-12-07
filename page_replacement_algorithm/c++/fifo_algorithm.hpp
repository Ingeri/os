#ifndef FIFO_ALGORITHM_HPP
#define FIFO_ALGORITHM_HPP
inline Result simulateFifo(const std::vector<int>& pages, int count, bool trace) {
    std::vector<int> frames(static_cast<std::size_t>(count), EMPTY);
    int next = 0, hits = 0, faults = 0;
    if (trace) std::cout << "\n--- FIFO Trace ---\n";
    for (std::size_t step = 0; step < pages.size(); ++step) {
        const int page = pages[step];
        const bool hit = findIndex(frames, page) != -1;
        if (hit) ++hits;
        else { ++faults; frames[next] = page; next = (next + 1) % count; }
        if (trace) { std::cout << "Step " << std::setw(2) << step + 1 << " | Page " << std::setw(2) << page << " | "; printFrames(frames); std::cout << " | " << (hit ? "Hit" : "Fault") << '\n'; }
    }
    return {frames, hits, faults};
}
#endif
