#include <pthread.h>
#include <stdio.h>

#define INCREMENTS 1000

static int shared_counter = 0;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

static void *worker(void *unused) {
    (void)unused;
    for (int i = 0; i < INCREMENTS; i++) {
        pthread_mutex_lock(&mutex);
        shared_counter++;
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main(void) {
    pthread_t first;
    pthread_t second;

    pthread_create(&first, NULL, worker, NULL);
    pthread_create(&second, NULL, worker, NULL);
    pthread_join(first, NULL);
    pthread_join(second, NULL);

    printf("Expected counter: %d\n", 2 * INCREMENTS);
    printf("Actual final counter: %d\n", shared_counter);
    pthread_mutex_destroy(&mutex);
    return shared_counter == 2 * INCREMENTS ? 0 : 1;
}
