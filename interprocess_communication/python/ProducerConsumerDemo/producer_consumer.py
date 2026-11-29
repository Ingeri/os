from threading import Semaphore, Thread

BUFFER_SIZE = 5
TARGET_ITEMS = 10
buffer = [0] * BUFFER_SIZE
in_index = 0
out_index = 0
mutex = Semaphore(1)
empty = Semaphore(BUFFER_SIZE)
full = Semaphore(0)


def produce() -> None:
    global in_index
    for item in range(1, TARGET_ITEMS + 1):
        empty.acquire()
        mutex.acquire()
        buffer[in_index] = item
        print(f"Produced: {buffer[in_index]} at index {in_index}")
        in_index = (in_index + 1) % BUFFER_SIZE
        mutex.release()
        full.release()


def consume() -> None:
    global out_index
    for _ in range(TARGET_ITEMS):
        full.acquire()
        mutex.acquire()
        item = buffer[out_index]
        print(f"Consumed: {item} from index {out_index}")
        out_index = (out_index + 1) % BUFFER_SIZE
        mutex.release()
        empty.release()


def main() -> None:
    producer = Thread(target=produce)
    consumer = Thread(target=consume)
    producer.start()
    consumer.start()
    producer.join()
    consumer.join()
    print("All items produced and consumed.")


if __name__ == "__main__":
    main()
