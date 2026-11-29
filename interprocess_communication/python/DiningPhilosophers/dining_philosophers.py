from threading import Lock, Thread

PHILOSOPHERS = 5
MEALS = 2
chopsticks = [Lock() for _ in range(PHILOSOPHERS)]


def dine(philosopher_id: int) -> None:
    left = philosopher_id
    right = (philosopher_id + 1) % PHILOSOPHERS
    first, second = sorted((left, right))

    for meal in range(1, MEALS + 1):
        print(f"Philosopher {philosopher_id} is thinking.")
        with chopsticks[first], chopsticks[second]:
            print(f"Philosopher {philosopher_id} is eating (meal {meal}).")


def main() -> None:
    philosophers = [
        Thread(target=dine, args=(philosopher_id,))
        for philosopher_id in range(PHILOSOPHERS)
    ]
    for philosopher in philosophers:
        philosopher.start()
    for philosopher in philosophers:
        philosopher.join()
    print("All philosophers have finished eating.")


if __name__ == "__main__":
    main()
