const CAPACITY = 5;
const ITEMS = 5;

class BoundedBuffer {
  private readonly buffer: number[] = [];
  private readonly waitingProducers: Array<() => void> = [];
  private readonly waitingConsumers: Array<() => void> = [];

  async produce(item: number): Promise<void> {
    while (this.buffer.length === CAPACITY) {
      await new Promise<void>((resolve) => this.waitingProducers.push(resolve));
    }
    this.buffer.push(item);
    console.log(`Monitor produced: ${item}`);
    this.waitingConsumers.shift()?.();
  }

  async consume(): Promise<number> {
    while (this.buffer.length === 0) {
      await new Promise<void>((resolve) => this.waitingConsumers.push(resolve));
    }
    const item = this.buffer.shift();
    if (item === undefined) {
      throw new Error("Buffer unexpectedly became empty.");
    }
    console.log(`Monitor consumed: ${item}`);
    this.waitingProducers.shift()?.();
    return item;
  }
}

async function main(): Promise<void> {
  const monitor = new BoundedBuffer();
  const produceItems = async (): Promise<void> => {
    for (let item = 1; item <= ITEMS; item++) {
      await monitor.produce(item);
    }
  };
  const consumeItems = async (): Promise<void> => {
    for (let count = 0; count < ITEMS; count++) {
      await monitor.consume();
    }
  };
  await Promise.all([produceItems(), consumeItems()]);
}

void main();
