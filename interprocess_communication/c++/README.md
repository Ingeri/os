# Interprocess Communication examples in C++

These examples mirror the four Java synchronization demos. They use C++20
threads, counting semaphores, mutexes, and condition variables. Despite the
parent folder name, these examples synchronize threads in one process, not
separate processes.

## Build and run

From this folder, compile and run any example with:

```sh
g++ -std=c++20 -Wall -Wextra -pthread ProducerConsumerDemo/producer_consumer.cpp -o /tmp/producer_consumer && /tmp/producer_consumer
g++ -std=c++20 -Wall -Wextra -pthread DiningPhilosophers/dining_philosophers.cpp -o /tmp/dining_philosophers && /tmp/dining_philosophers
g++ -std=c++20 -Wall -Wextra -pthread MutualExclusionDemo/mutual_exclusion.cpp -o /tmp/mutual_exclusion && /tmp/mutual_exclusion
g++ -std=c++20 -Wall -Wextra -pthread MonitorDemo/monitor_demo.cpp -o /tmp/monitor_demo && /tmp/monitor_demo
```

`ProducerConsumerDemo` uses counting semaphores and a bounded circular buffer.
`DiningPhilosophers` demonstrates deadlock-safe utensil locking.
`MutualExclusionDemo` protects a shared counter with a mutex.
`MonitorDemo` uses a mutex and condition variables to guard a bounded queue.
