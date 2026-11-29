from collections import deque
from threading import Condition, Thread

CAPACITY = 5
ITEMS = 5


class BoundedBuffer:
    def __init__(self) -> None:
        self._buffer: deque[int] = deque()
        self._condition = Condition()

    def produce(self, item: int) -> None:
        with self._condition:
            while len(self._buffer) == CAPACITY:
                self._condition.wait()
            self._buffer.append(item)
            print(f"Monitor produced: {item}")
            self._condition.notify_all()

    def consume(self) -> int:
        with self._condition:
            while not self._buffer:
                self._condition.wait()
            item = self._buffer.popleft()
            print(f"Monitor consumed: {item}")
            self._condition.notify_all()
            return item


def main() -> None:
    monitor = BoundedBuffer()

    def produce_items() -> None:
        for item in range(1, ITEMS + 1):
            monitor.produce(item)

    def consume_items() -> None:
        for _ in range(ITEMS):
            monitor.consume()

    producer = Thread(target=produce_items)
    consumer = Thread(target=consume_items)
    producer.start()
    consumer.start()
    producer.join()
    consumer.join()


if __name__ == "__main__":
    main()
