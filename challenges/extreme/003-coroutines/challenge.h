#ifndef CHALLENGE_H
#define CHALLENGE_H

#include <stddef.h>

#define CO_STATUS_SUSPENDED 0
#define CO_STATUS_RUNNING   1
#define CO_STATUS_FINISHED  2

struct Coroutine {
    void* stack;
    size_t stack_size;
    void* context;
    int status;
    void (*func)(void*);
    void* arg;
};

struct Coroutine* coroutine_create(void (*func)(void*), void* arg, size_t stack_size);
int coroutine_resume(struct Coroutine* co);
void coroutine_yield(void);
int coroutine_status(struct Coroutine* co);
int coroutine_is_finished(struct Coroutine* co);
void coroutine_destroy(struct Coroutine* co);

#endif // CHALLENGE_H

