#include <pthread.h>
#include <stdio.h>

#define PHILOSOPHERS 5
#define MEALS 2

static pthread_mutex_t chopsticks[PHILOSOPHERS];

static void *philosopher(void *argument) {
    int id = *(int *)argument;
    int first = id;
    int second = (id + 1) % PHILOSOPHERS;
    if (first > second) {
        int temporary = first;
        first = second;
        second = temporary;
    }

    for (int meal = 1; meal <= MEALS; meal++) {
        printf("Philosopher %d is thinking.\n", id);
        pthread_mutex_lock(&chopsticks[first]);
        pthread_mutex_lock(&chopsticks[second]);
        printf("Philosopher %d is eating (meal %d).\n", id, meal);
        pthread_mutex_unlock(&chopsticks[second]);
        pthread_mutex_unlock(&chopsticks[first]);
    }
    return NULL;
}

int main(void) {
    pthread_t threads[PHILOSOPHERS];
    int ids[PHILOSOPHERS];

    for (int i = 0; i < PHILOSOPHERS; i++) {
        pthread_mutex_init(&chopsticks[i], NULL);
    }
    for (int i = 0; i < PHILOSOPHERS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, philosopher, &ids[i]);
    }
    for (int i = 0; i < PHILOSOPHERS; i++) {
        pthread_join(threads[i], NULL);
        pthread_mutex_destroy(&chopsticks[i]);
    }

    puts("All philosophers have finished eating.");
    return 0;
}
