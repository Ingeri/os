from threading import Lock, Thread

INCREMENTS = 1_000
shared_counter = 0
mutex = Lock()


def worker() -> None:
    global shared_counter
    for _ in range(INCREMENTS):
        with mutex:
            shared_counter += 1


def main() -> None:
    workers = [Thread(target=worker), Thread(target=worker)]
    for thread in workers:
        thread.start()
    for thread in workers:
        thread.join()

    expected = 2 * INCREMENTS
    print(f"Expected counter: {expected}")
    print(f"Actual final counter: {shared_counter}")
    if shared_counter != expected:
        raise RuntimeError("Counter value differs from the expected result.")


if __name__ == "__main__":
    main()
