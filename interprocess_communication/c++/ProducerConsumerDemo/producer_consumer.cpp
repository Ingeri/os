#include <array>
#include <iostream>
#include <semaphore>
#include <thread>

namespace {
constexpr int buffer_size = 5;
constexpr int target_items = 10;

std::array<int, buffer_size> buffer{};
int in = 0;
int out = 0;
std::counting_semaphore<buffer_size> mutex{1};
std::counting_semaphore<buffer_size> empty{buffer_size};
std::counting_semaphore<buffer_size> full{0};
}

int main() {
    std::thread producer([] {
        for (int item = 1; item <= target_items; ++item) {
            empty.acquire();
            mutex.acquire();
            buffer[in] = item;
            std::cout << "Produced: " << buffer[in] << " at index " << in << '\n';
            in = (in + 1) % buffer_size;
            mutex.release();
            full.release();
        }
    });

    std::thread consumer([] {
        for (int count = 0; count < target_items; ++count) {
            full.acquire();
            mutex.acquire();
            const int item = buffer[out];
            std::cout << "Consumed: " << item << " from index " << out << '\n';
            out = (out + 1) % buffer_size;
            mutex.release();
            empty.release();
        }
    });

    producer.join();
    consumer.join();
    std::cout << "All items produced and consumed.\n";
}
