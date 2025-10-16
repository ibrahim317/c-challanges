#ifndef CHALLENGE_H
#define CHALLENGE_H

#include <stddef.h>

struct GenericNode {
    void* data;
    size_t data_size;
    struct GenericNode* next;
};

struct GenericList {
    struct GenericNode* head;
    size_t size;
};

struct GenericList* create_generic_list(void);
int list_push_front(struct GenericList* list, void* data, size_t data_size);
void* list_pop_front(struct GenericList* list, size_t* data_size);
void* list_get(struct GenericList* list, size_t index, size_t* data_size);
void list_foreach(struct GenericList* list, void (*func)(void*, size_t));
size_t list_size(struct GenericList* list);
void destroy_generic_list(struct GenericList* list);

#endif // CHALLENGE_H

