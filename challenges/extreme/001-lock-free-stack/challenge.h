#ifndef CHALLENGE_H
#define CHALLENGE_H

#include <stddef.h>
#include <stdatomic.h>

struct LFNode {
    void* data;
    struct LFNode* next;
};

struct LockFreeStack {
    _Atomic(struct LFNode*) head;
    _Atomic(size_t) size;
};

struct LockFreeStack* create_lf_stack(void);
int lf_push(struct LockFreeStack* stack, void* data);
void* lf_pop(struct LockFreeStack* stack);
size_t lf_size(struct LockFreeStack* stack);
int lf_is_empty(struct LockFreeStack* stack);
void destroy_lf_stack(struct LockFreeStack* stack);

#endif // CHALLENGE_H

