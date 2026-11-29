const CAPACITY = 5;
const ITEMS = 5;

class BoundedBuffer {
  #buffer = [];
  #waitingProducers = [];
  #waitingConsumers = [];

  async produce(item) {
    while (this.#buffer.length === CAPACITY) {
      await new Promise((resolve) => this.#waitingProducers.push(resolve));
    }
    this.#buffer.push(item);
    console.log(`Monitor produced: ${item}`);
    this.#waitingConsumers.shift()?.();
  }

  async consume() {
    while (this.#buffer.length === 0) {
      await new Promise((resolve) => this.#waitingConsumers.push(resolve));
    }
    const item = this.#buffer.shift();
    console.log(`Monitor consumed: ${item}`);
    this.#waitingProducers.shift()?.();
    return item;
  }
}

const monitor = new BoundedBuffer();
async function produceItems() {
  for (let item = 1; item <= ITEMS; item++) {
    await monitor.produce(item);
  }
}
async function consumeItems() {
  for (let count = 0; count < ITEMS; count++) {
    await monitor.consume();
  }
}

await Promise.all([produceItems(), consumeItems()]);
