#include <array>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

namespace {
constexpr int philosopher_count = 5;
constexpr int meals = 2;
std::array<std::mutex, philosopher_count> chopsticks;
}

int main() {
    std::vector<std::thread> philosophers;
    for (int id = 0; id < philosopher_count; ++id) {
        philosophers.emplace_back([id] {
            const int left = id;
            const int right = (id + 1) % philosopher_count;
            const int first = left < right ? left : right;
            const int second = left < right ? right : left;

            for (int meal = 1; meal <= meals; ++meal) {
                std::cout << "Philosopher " << id << " is thinking.\n";
                std::scoped_lock utensils(chopsticks[first], chopsticks[second]);
                std::cout << "Philosopher " << id << " is eating (meal " << meal << ").\n";
            }
        });
    }
    for (auto &philosopher : philosophers) {
        philosopher.join();
    }
    std::cout << "All philosophers have finished eating.\n";
}
