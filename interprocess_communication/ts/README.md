# Interprocess Communication examples in TypeScript

These examples mirror the four Java synchronization demos with typed async
tasks and a small semaphore helper. JavaScript/TypeScript tasks run
cooperatively on the event loop; they demonstrate synchronization patterns
but do not create OS threads or communicate between separate processes.

## Install and run

From this folder, install the local development tools and run any example:

```sh
npm install
npm run producer-consumer
npm run dining-philosophers
npm run mutual-exclusion
npm run monitor
```

Run `npm run typecheck` to type-check all examples. The first three examples
use `semaphore.ts`; the monitor example encapsulates its bounded buffer and
waiting queues in one class.
