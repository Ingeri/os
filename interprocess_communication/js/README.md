# Interprocess Communication examples in JavaScript

These examples mirror the four Java synchronization demos with async tasks and
a small semaphore helper. JavaScript runs these tasks cooperatively on the
event loop; they demonstrate synchronization patterns but do not create OS
threads or communicate between separate processes.

## Run

Use Node.js with ES module and top-level `await` support (Node.js 18 or later).
From this folder, run:

```sh
node ProducerConsumerDemo/producer_consumer.js
node DiningPhilosophers/dining_philosophers.js
node MutualExclusionDemo/mutual_exclusion.js
node MonitorDemo/monitor_demo.js
```

The first three examples use the shared `semaphore.js` helper. The monitor
example encapsulates its bounded buffer and waiting queues in one class.
