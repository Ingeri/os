import { Semaphore } from "../semaphore.js";

const BUFFER_SIZE = 5;
const TARGET_ITEMS = 10;
const buffer: number[] = new Array(BUFFER_SIZE);
let inIndex = 0;
let outIndex = 0;
const mutex = new Semaphore(1);
const empty = new Semaphore(BUFFER_SIZE);
const full = new Semaphore(0);

async function produce(): Promise<void> {
  for (let item = 1; item <= TARGET_ITEMS; item++) {
    await empty.acquire();
    await mutex.acquire();
    buffer[inIndex] = item;
    console.log(`Produced: ${buffer[inIndex]} at index ${inIndex}`);
    inIndex = (inIndex + 1) % BUFFER_SIZE;
    mutex.release();
    full.release();
  }
}

async function consume(): Promise<void> {
  for (let count = 0; count < TARGET_ITEMS; count++) {
    await full.acquire();
    await mutex.acquire();
    const item = buffer[outIndex];
    console.log(`Consumed: ${item} from index ${outIndex}`);
    outIndex = (outIndex + 1) % BUFFER_SIZE;
    mutex.release();
    empty.release();
  }
}

async function main(): Promise<void> {
  await Promise.all([produce(), consume()]);
  console.log("All items produced and consumed.");
}

void main();
