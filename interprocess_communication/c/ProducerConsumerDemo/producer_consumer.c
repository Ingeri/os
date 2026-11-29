#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>

#define BUFFER_SIZE 5
#define TARGET_ITEMS 10

static int buffer[BUFFER_SIZE];
static int in = 0;
static int out = 0;
static sem_t mutex;
static sem_t empty;
static sem_t full;

static void *produce(void *unused) {
    (void)unused;
    for (int item = 1; item <= TARGET_ITEMS; item++) {
        sem_wait(&empty);
        sem_wait(&mutex);

        buffer[in] = item;
        printf("Produced: %d at index %d\n", buffer[in], in);
        in = (in + 1) % BUFFER_SIZE;

        sem_post(&mutex);
        sem_post(&full);
    }
    return NULL;
}

static void *consume(void *unused) {
    (void)unused;
    for (int count = 0; count < TARGET_ITEMS; count++) {
        sem_wait(&full);
        sem_wait(&mutex);

        int item = buffer[out];
        printf("Consumed: %d from index %d\n", item, out);
        out = (out + 1) % BUFFER_SIZE;

        sem_post(&mutex);
        sem_post(&empty);
    }
    return NULL;
}

int main(void) {
    pthread_t producer;
    pthread_t consumer;

    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);

    pthread_create(&producer, NULL, produce, NULL);
    pthread_create(&consumer, NULL, consume, NULL);
    pthread_join(producer, NULL);
    pthread_join(consumer, NULL);

    sem_destroy(&full);
    sem_destroy(&empty);
    sem_destroy(&mutex);
    puts("All items produced and consumed.");
    return 0;
}
