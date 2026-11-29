# Interprocess Communication examples in C

These examples mirror the four Java synchronization demos. They use POSIX
threads (`pthreads`), semaphores, mutexes, and condition variables. Despite the
parent folder name, these particular examples synchronize threads in one
process; they do not communicate between separate processes.

## Build and run

From this folder, compile and run any example with:

```sh
gcc -std=c11 -Wall -Wextra -pthread ProducerConsumerDemo/producer_consumer.c -o /tmp/producer_consumer && /tmp/producer_consumer
gcc -std=c11 -Wall -Wextra -pthread DiningPhilosophers/dining_philosophers.c -o /tmp/dining_philosophers && /tmp/dining_philosophers
gcc -std=c11 -Wall -Wextra -pthread MutualExclusionDemo/mutual_exclusion.c -o /tmp/mutual_exclusion && /tmp/mutual_exclusion
gcc -std=c11 -Wall -Wextra -pthread MonitorDemo/monitor_demo.c -o /tmp/monitor_demo && /tmp/monitor_demo
```

`ProducerConsumerDemo` uses counting semaphores and a bounded circular buffer.
`DiningPhilosophers` orders chopstick acquisition to prevent deadlock.
`MutualExclusionDemo` protects a shared counter with a mutex.
`MonitorDemo` combines a mutex and condition variables around a bounded buffer.
