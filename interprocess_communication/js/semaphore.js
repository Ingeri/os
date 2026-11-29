export class Semaphore {
  #permits;
  #waiters = [];

  constructor(permits) {
    if (!Number.isInteger(permits) || permits < 0) {
      throw new RangeError("Semaphore permits must be a non-negative integer.");
    }
    this.#permits = permits;
  }

  acquire() {
    if (this.#permits > 0) {
      this.#permits--;
      return Promise.resolve();
    }
    return new Promise((resolve) => this.#waiters.push(resolve));
  }

  release() {
    const next = this.#waiters.shift();
    if (next) {
      next();
    } else {
      this.#permits++;
    }
  }
}
