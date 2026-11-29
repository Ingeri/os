import { Semaphore } from "../semaphore.js";

const PHILOSOPHERS = 5;
const MEALS = 2;
const chopsticks = Array.from(
  { length: PHILOSOPHERS },
  () => new Semaphore(1),
);

async function dine(id: number): Promise<void> {
  const first = Math.min(id, (id + 1) % PHILOSOPHERS);
  const second = Math.max(id, (id + 1) % PHILOSOPHERS);

  for (let meal = 1; meal <= MEALS; meal++) {
    console.log(`Philosopher ${id} is thinking.`);
    await chopsticks[first].acquire();
    await chopsticks[second].acquire();
    console.log(`Philosopher ${id} is eating (meal ${meal}).`);
    chopsticks[second].release();
    chopsticks[first].release();
  }
}

async function main(): Promise<void> {
  await Promise.all(
    Array.from({ length: PHILOSOPHERS }, (_, id) => dine(id)),
  );
  console.log("All philosophers have finished eating.");
}

void main();
