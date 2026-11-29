# Interprocess Communication examples in Python

These examples mirror the four Java synchronization demos using Python's
`threading` module. Despite the parent folder name, these examples synchronize
threads in one process; they do not communicate between separate processes.

## Run

Run each example from this folder with `uv`:

```sh
uv run python ProducerConsumerDemo/producer_consumer.py
uv run python DiningPhilosophers/dining_philosophers.py
uv run python MutualExclusionDemo/mutual_exclusion.py
uv run python MonitorDemo/monitor_demo.py
```

No third-party packages are required. The producer/consumer example uses
semaphores, dining philosophers uses ordered lock acquisition, mutual
exclusion protects a shared counter, and the monitor example uses a
`Condition`-guarded bounded buffer.
