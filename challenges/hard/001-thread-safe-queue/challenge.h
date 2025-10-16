#ifndef CHALLENGE_H
#define CHALLENGE_H

#include <stddef.h>
#include <pthread.h>

struct ThreadSafeQueue {
    int* buffer;
    size_t capacity;
    size_t size;
    size_t head;
    size_t tail;
    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
};

struct ThreadSafeQueue* create_ts_queue(size_t capacity);
int ts_enqueue(struct ThreadSafeQueue* queue, int value);
int ts_dequeue(struct ThreadSafeQueue* queue, int* value);
int ts_try_enqueue(struct ThreadSafeQueue* queue, int value);
int ts_try_dequeue(struct ThreadSafeQueue* queue, int* value);
size_t ts_size(struct ThreadSafeQueue* queue);
void destroy_ts_queue(struct ThreadSafeQueue* queue);

#endif // CHALLENGE_H

