#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

namespace {
constexpr std::size_t capacity = 5;
constexpr int items = 5;

class BoundedBuffer {
public:
    void produce(int item) {
        std::unique_lock<std::mutex> lock(mutex_);
        not_full_.wait(lock, [this] { return buffer_.size() < capacity; });
        buffer_.push(item);
        std::cout << "Monitor produced: " << item << '\n';
        not_empty_.notify_one();
    }

    int consume() {
        std::unique_lock<std::mutex> lock(mutex_);
        not_empty_.wait(lock, [this] { return !buffer_.empty(); });
        const int item = buffer_.front();
        buffer_.pop();
        std::cout << "Monitor consumed: " << item << '\n';
        not_full_.notify_one();
        return item;
    }

private:
    std::queue<int> buffer_;
    std::mutex mutex_;
    std::condition_variable not_full_;
    std::condition_variable not_empty_;
};
}

int main() {
    BoundedBuffer monitor;
    std::thread producer([&monitor] {
        for (int item = 1; item <= items; ++item) {
            monitor.produce(item);
        }
    });
    std::thread consumer([&monitor] {
        for (int i = 0; i < items; ++i) {
            monitor.consume();
        }
    });
    producer.join();
    consumer.join();
}
