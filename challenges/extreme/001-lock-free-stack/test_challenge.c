#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>
#include <pthread.h>
#include <stdatomic.h>

#include "challenge.h"

static void test_create_lf_stack(void **state) {
    (void) state;
    
    struct LockFreeStack* stack = create_lf_stack();
    assert_non_null(stack);
    assert_int_equal(lf_is_empty(stack), 1);
    
    destroy_lf_stack(stack);
}

static void test_single_threaded_push_pop(void **state) {
    (void) state;
    
    struct LockFreeStack* stack = create_lf_stack();
    
    int x = 42;
    lf_push(stack, &x);
    
    void* data = lf_pop(stack);
    assert_int_equal(*(int*)data, 42);
    
    destroy_lf_stack(stack);
}

static void test_multiple_pushes(void **state) {
    (void) state;
    
    struct LockFreeStack* stack = create_lf_stack();
    
    int a = 1, b = 2, c = 3;
    lf_push(stack, &a);
    lf_push(stack, &b);
    lf_push(stack, &c);
    
    assert_int_equal(lf_size(stack), 3);
    
    void* data = lf_pop(stack);
    assert_int_equal(*(int*)data, 3);  // LIFO
    
    destroy_lf_stack(stack);
}

static void test_empty_pop(void **state) {
    (void) state;
    
    struct LockFreeStack* stack = create_lf_stack();
    
    void* data = lf_pop(stack);
    assert_null(data);
    
    destroy_lf_stack(stack);
}

static void test_push_pop_cycle(void **state) {
    (void) state;
    
    struct LockFreeStack* stack = create_lf_stack();
    
    int x = 100;
    lf_push(stack, &x);
    lf_pop(stack);
    
    assert_int_equal(lf_is_empty(stack), 1);
    
    destroy_lf_stack(stack);
}

static void test_null_handling(void **state) {
    (void) state;
    
    assert_int_equal(lf_push(NULL, (void*)0x1234), -1);
    assert_null(lf_pop(NULL));
    assert_int_equal(lf_size(NULL), 0);
    assert_int_equal(lf_is_empty(NULL), 1);
    
    destroy_lf_stack(NULL);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_create_lf_stack),
        cmocka_unit_test(test_single_threaded_push_pop),
        cmocka_unit_test(test_multiple_pushes),
        cmocka_unit_test(test_empty_pop),
        cmocka_unit_test(test_push_pop_cycle),
        cmocka_unit_test(test_null_handling),
    };
    
    return cmocka_run_group_tests(tests, NULL, NULL);
}

