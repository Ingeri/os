import { Semaphore } from "../semaphore.js";

const INCREMENTS = 1_000;
let sharedCounter = 0;
const mutex = new Semaphore(1);

async function worker(): Promise<void> {
  for (let i = 0; i < INCREMENTS; i++) {
    await mutex.acquire();
    sharedCounter++;
    mutex.release();
  }
}

async function main(): Promise<void> {
  await Promise.all([worker(), worker()]);
  const expected = 2 * INCREMENTS;
  console.log(`Expected counter: ${expected}`);
  console.log(`Actual final counter: ${sharedCounter}`);
  if (sharedCounter !== expected) {
    throw new Error("Counter value differs from the expected result.");
  }
}

void main();
