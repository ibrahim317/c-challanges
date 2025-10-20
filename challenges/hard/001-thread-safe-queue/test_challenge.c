#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>
#include <pthread.h>

#include "challenge.h"

static void test_create_ts_queue(void **state) {
    (void) state;
    struct ThreadSafeQueue* queue = create_ts_queue(10);
    
    assert_non_null(queue);
    assert_int_equal(ts_size(queue), 0);
    
    destroy_ts_queue(queue);
}

static void test_single_threaded_enqueue_dequeue(void **state) {
    (void) state;
    struct ThreadSafeQueue* queue = create_ts_queue(5);
    
    ts_enqueue(queue, 10);
    ts_enqueue(queue, 20);
    ts_enqueue(queue, 30);
    
    int value;
    ts_dequeue(queue, &value);
    assert_int_equal(value, 10);
    
    ts_dequeue(queue, &value);
    assert_int_equal(value, 20);
    
    destroy_ts_queue(queue);
}

static void test_try_operations(void **state) {
    (void) state;
    struct ThreadSafeQueue* queue = create_ts_queue(2);
    
    assert_int_equal(ts_try_enqueue(queue, 10), 0);
    assert_int_equal(ts_try_enqueue(queue, 20), 0);
    assert_int_equal(ts_try_enqueue(queue, 30), -1);  // Full
    
    int value;
    assert_int_equal(ts_try_dequeue(queue, &value), 0);
    assert_int_equal(value, 10);
    
    destroy_ts_queue(queue);
}

static void test_try_dequeue_empty(void **state) {
    (void) state;
    struct ThreadSafeQueue* queue = create_ts_queue(5);
    
    int value;
    assert_int_equal(ts_try_dequeue(queue, &value), -1);  // Empty
    
    destroy_ts_queue(queue);
}

static void test_circular_buffer(void **state) {
    (void) state;
    struct ThreadSafeQueue* queue = create_ts_queue(3);
    
    ts_enqueue(queue, 1);
    ts_enqueue(queue, 2);
    ts_enqueue(queue, 3);
    
    int value;
    ts_dequeue(queue, &value);
    ts_dequeue(queue, &value);
    
    ts_enqueue(queue, 4);
    ts_enqueue(queue, 5);
    
    ts_dequeue(queue, &value);
    assert_int_equal(value, 3);
    ts_dequeue(queue, &value);
    assert_int_equal(value, 4);
    
    destroy_ts_queue(queue);
}

static void test_null_handling(void **state) {
    (void) state;
    
    assert_int_equal(ts_enqueue(NULL, 10), -1);
    
    int value;
    assert_int_equal(ts_dequeue(NULL, &value), -1);
    assert_int_equal(ts_size(NULL), 0);
    
    destroy_ts_queue(NULL);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_create_ts_queue),
        cmocka_unit_test(test_single_threaded_enqueue_dequeue),
        cmocka_unit_test(test_try_operations),
        cmocka_unit_test(test_try_dequeue_empty),
        cmocka_unit_test(test_circular_buffer),
        cmocka_unit_test(test_null_handling),
    };
    
    return cmocka_run_group_tests(tests, NULL, NULL);
}

