#include <pthread.h>
#include <stdio.h>

#define CAPACITY 5
#define ITEMS 5

typedef struct {
    int buffer[CAPACITY];
    int head;
    int tail;
    int count;
    pthread_mutex_t mutex;
    pthread_cond_t not_full;
    pthread_cond_t not_empty;
} bounded_buffer;

static bounded_buffer monitor = {
    .head = 0,
    .tail = 0,
    .count = 0,
    .mutex = PTHREAD_MUTEX_INITIALIZER,
    .not_full = PTHREAD_COND_INITIALIZER,
    .not_empty = PTHREAD_COND_INITIALIZER,
};

static void produce(int item) {
    pthread_mutex_lock(&monitor.mutex);
    while (monitor.count == CAPACITY) {
        pthread_cond_wait(&monitor.not_full, &monitor.mutex);
    }
    monitor.buffer[monitor.tail] = item;
    monitor.tail = (monitor.tail + 1) % CAPACITY;
    monitor.count++;
    printf("Monitor produced: %d\n", item);
    pthread_cond_signal(&monitor.not_empty);
    pthread_mutex_unlock(&monitor.mutex);
}

static int consume(void) {
    pthread_mutex_lock(&monitor.mutex);
    while (monitor.count == 0) {
        pthread_cond_wait(&monitor.not_empty, &monitor.mutex);
    }
    int item = monitor.buffer[monitor.head];
    monitor.head = (monitor.head + 1) % CAPACITY;
    monitor.count--;
    printf("Monitor consumed: %d\n", item);
    pthread_cond_signal(&monitor.not_full);
    pthread_mutex_unlock(&monitor.mutex);
    return item;
}

static void *producer(void *unused) {
    (void)unused;
    for (int i = 1; i <= ITEMS; i++) {
        produce(i);
    }
    return NULL;
}

static void *consumer(void *unused) {
    (void)unused;
    for (int i = 0; i < ITEMS; i++) {
        consume();
    }
    return NULL;
}

int main(void) {
    pthread_t producer_thread;
    pthread_t consumer_thread;

    pthread_create(&producer_thread, NULL, producer, NULL);
    pthread_create(&consumer_thread, NULL, consumer, NULL);
    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    pthread_cond_destroy(&monitor.not_empty);
    pthread_cond_destroy(&monitor.not_full);
    pthread_mutex_destroy(&monitor.mutex);
    return 0;
}
