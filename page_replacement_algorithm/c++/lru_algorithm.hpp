#ifndef LRU_ALGORITHM_HPP
#define LRU_ALGORITHM_HPP
inline Result simulateLru(const std::vector<int>& pages, int count, bool trace) {
    std::vector<int> frames(static_cast<std::size_t>(count), EMPTY), used(static_cast<std::size_t>(count), -1);
    int hits = 0, faults = 0;
    if (trace) std::cout << "\n--- LRU Trace ---\n";
    for (std::size_t step = 0; step < pages.size(); ++step) {
        const int page = pages[step], index = findIndex(frames, page);
        const bool hit = index != -1;
        if (hit) { ++hits; used[index] = static_cast<int>(step); }
        else {
            ++faults; int target = findIndex(frames, EMPTY);
            if (target == -1) { target = 0; for (int i = 1; i < count; ++i) if (used[i] < used[target]) target = i; }
            frames[target] = page; used[target] = static_cast<int>(step);
        }
        if (trace) { std::cout << "Step " << std::setw(2) << step + 1 << " | Page " << std::setw(2) << page << " | "; printFrames(frames); std::cout << " | " << (hit ? "Hit" : "Fault") << '\n'; }
    }
    return {frames, hits, faults};
}
#endif
