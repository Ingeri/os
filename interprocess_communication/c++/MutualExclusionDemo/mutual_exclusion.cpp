#include <iostream>
#include <mutex>
#include <thread>

namespace {
constexpr int increments = 1000;
int shared_counter = 0;
std::mutex mutex;

void worker() {
    for (int i = 0; i < increments; ++i) {
        std::lock_guard<std::mutex> lock(mutex);
        ++shared_counter;
    }
}
}

int main() {
    std::thread first(worker);
    std::thread second(worker);
    first.join();
    second.join();

    std::cout << "Expected counter: " << 2 * increments << '\n';
    std::cout << "Actual final counter: " << shared_counter << '\n';
    return shared_counter == 2 * increments ? 0 : 1;
}
