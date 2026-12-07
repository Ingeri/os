#ifndef PRA_HPP
#define PRA_HPP

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace pra {

constexpr int EMPTY = -1;

enum class Algorithm { FIFO, LRU, OPTIMAL };

struct Input {
    std::vector<int> pages;
    int frame_count;
};

struct Result {
    std::vector<int> frames;
    int hits;
    int faults;
};

inline int findIndex(const std::vector<int>& values, int target) {
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (values[i] == target) return static_cast<int>(i);
    }
    return -1;
}

inline void printFrames(const std::vector<int>& frames) {
    std::cout << "[";
    for (int page : frames) {
        if (page == EMPTY) std::cout << " .";
        else std::cout << " " << page;
    }
    std::cout << " ]";
}

inline bool readInput(Input& input) {
    int count;
    std::cout << "Enter number of page references: ";
    if (!(std::cin >> count) || count <= 0) {
        std::cerr << "Invalid number of references.\n";
        return false;
    }

    std::cout << "Enter number of frames: ";
    if (!(std::cin >> input.frame_count) || input.frame_count <= 0) {
        std::cerr << "Invalid number of frames.\n";
        return false;
    }

    input.pages.resize(static_cast<std::size_t>(count));
    std::cout << "Enter " << count << " page numbers: ";
    for (int& page : input.pages) {
        if (!(std::cin >> page) || page < 0) {
            std::cerr << "Invalid page input; page numbers must be non-negative integers.\n";
            return false;
        }
    }
    return true;
}

inline const char* algorithmName(Algorithm algorithm) {
    switch (algorithm) {
        case Algorithm::FIFO: return "FIFO";
        case Algorithm::LRU: return "LRU";
        case Algorithm::OPTIMAL: return "Optimal";
    }
    return "Unknown";
}

#include "fifo_algorithm.hpp"
#include "lru_algorithm.hpp"
#include "optimal_algorithm.hpp"

inline Result simulate(const std::vector<int>& pages, int frame_count,
                       Algorithm algorithm, bool show_trace) {
    switch (algorithm) {
        case Algorithm::FIFO: return simulateFifo(pages, frame_count, show_trace);
        case Algorithm::LRU: return simulateLru(pages, frame_count, show_trace);
        case Algorithm::OPTIMAL: return simulateOptimal(pages, frame_count, show_trace);
    }
    return {{}, 0, 0};
}

inline void printSummary(const char* name, const Result& result, int total) {
    const double hit_ratio = static_cast<double>(result.hits) / total;
    const double fault_ratio = static_cast<double>(result.faults) / total;
    std::cout << "\n[" << name << "]\n  Final Frames : ";
    printFrames(result.frames);
    std::cout << "\n  Hits         : " << result.hits << " / " << total
              << "  (Hit Ratio  : " << std::fixed << std::setprecision(3) << hit_ratio
              << " / " << std::setprecision(1) << hit_ratio * 100 << "%)\n";
    std::cout << "  Faults       : " << result.faults << " / " << total
              << "  (Fault Ratio: " << std::fixed << std::setprecision(3) << fault_ratio
              << " / " << std::setprecision(1) << fault_ratio * 100 << "%)\n";
}

inline void printStandaloneSummary(const char* name, const Result& result, int total) {
    const double hit_ratio = static_cast<double>(result.hits) / total;
    const double fault_ratio = static_cast<double>(result.faults) / total;
    std::cout << "\n========== " << name << " RESULTS ==========\nFinal Frames : ";
    printFrames(result.frames);
    std::cout << "\nHits         : " << result.hits << "\nFaults       : " << result.faults
              << "\nHit Ratio    : " << std::fixed << std::setprecision(3) << hit_ratio
              << " (" << std::setprecision(1) << hit_ratio * 100 << "%)\n"
              << "Fault Ratio  : " << std::fixed << std::setprecision(3) << fault_ratio
              << " (" << std::setprecision(1) << fault_ratio * 100 << "%)\n";
}

inline int runStandalone(Algorithm algorithm) {
    Input input;
    if (!readInput(input)) return 1;
    const Result traced = simulate(input.pages, input.frame_count, algorithm, true);
    printStandaloneSummary(algorithmName(algorithm), traced, static_cast<int>(input.pages.size()));
    return 0;
}

inline int runAll() {
    Input input;
    if (!readInput(input)) return 1;
    const Result fifo = simulate(input.pages, input.frame_count, Algorithm::FIFO, true);
    const Result lru = simulate(input.pages, input.frame_count, Algorithm::LRU, true);
    const Result optimal = simulate(input.pages, input.frame_count, Algorithm::OPTIMAL, true);
    std::cout << "\n================ FINAL RESULTS ================\n";
    printSummary("FIFO", fifo, static_cast<int>(input.pages.size()));
    printSummary("LRU", lru, static_cast<int>(input.pages.size()));
    printSummary("Optimal", optimal, static_cast<int>(input.pages.size()));
    return 0;
}

}  // namespace pra

#endif
