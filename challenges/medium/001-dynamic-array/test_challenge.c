#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>
#include <stdlib.h>

#include "challenge.h"

static void test_create_dynamic_array_basic(void **state) {
    (void) state;
    
    struct DynamicArray* arr = create_dynamic_array(5);
    
    assert_non_null(arr);
    assert_non_null(arr->data);
    assert_int_equal(arr->size, 0);
    assert_int_equal(arr->capacity, 5);
    
    destroy_dynamic_array(arr);
}

static void test_create_dynamic_array_zero_capacity(void **state) {
    (void) state;
    
    struct DynamicArray* arr = create_dynamic_array(0);
    
    // Should handle zero capacity gracefully
    assert_non_null(arr);
    assert_int_equal(arr->capacity, 0);
    
    destroy_dynamic_array(arr);
}

static void test_push_back_basic(void **state) {
    (void) state;
    
    struct DynamicArray* arr = create_dynamic_array(2);
    
    assert_int_equal(push_back(arr, 10), 0);
    assert_int_equal(arr->size, 1);
    assert_int_equal(get_at(arr, 0), 10);
    
    assert_int_equal(push_back(arr, 20), 0);
    assert_int_equal(arr->size, 2);
    assert_int_equal(get_at(arr, 1), 20);
    
    destroy_dynamic_array(arr);
}

static void test_push_back_resize(void **state) {
    (void) state;
    
    struct DynamicArray* arr = create_dynamic_array(2);
    
    // Fill initial capacity
    push_back(arr, 10);
    push_back(arr, 20);
    
    // This should trigger resize
    assert_int_equal(push_back(arr, 30), 0);
    assert_int_equal(arr->size, 3);
    assert_true(arr->capacity >= 4); // Should be doubled
    
    // Verify all elements are still accessible
    assert_int_equal(get_at(arr, 0), 10);
    assert_int_equal(get_at(arr, 1), 20);
    assert_int_equal(get_at(arr, 2), 30);
    
    destroy_dynamic_array(arr);
}

static void test_pop_back_basic(void **state) {
    (void) state;
    
    struct DynamicArray* arr = create_dynamic_array(5);
    
    push_back(arr, 10);
    push_back(arr, 20);
    push_back(arr, 30);
    
    assert_int_equal(pop_back(arr), 30);
    assert_int_equal(arr->size, 2);
    
    assert_int_equal(pop_back(arr), 20);
    assert_int_equal(arr->size, 1);
    
    assert_int_equal(pop_back(arr), 10);
    assert_int_equal(arr->size, 0);
    
    destroy_dynamic_array(arr);
}

static void test_pop_back_empty(void **state) {
    (void) state;
    
    struct DynamicArray* arr = create_dynamic_array(5);
    
    assert_int_equal(pop_back(arr), 0);
    assert_int_equal(arr->size, 0);
    
    destroy_dynamic_array(arr);
}

static void test_get_at_basic(void **state) {
    (void) state;
    
    struct DynamicArray* arr = create_dynamic_array(5);
    
    push_back(arr, 100);
    push_back(arr, 200);
    push_back(arr, 300);
    
    assert_int_equal(get_at(arr, 0), 100);
    assert_int_equal(get_at(arr, 1), 200);
    assert_int_equal(get_at(arr, 2), 300);
    
    destroy_dynamic_array(arr);
}

static void test_get_at_invalid_index(void **state) {
    (void) state;
    
    struct DynamicArray* arr = create_dynamic_array(5);
    
    push_back(arr, 100);
    
    assert_int_equal(get_at(arr, 1), 0); // Out of bounds
    assert_int_equal(get_at(arr, 10), 0); // Way out of bounds
    
    destroy_dynamic_array(arr);
}

static void test_set_at_basic(void **state) {
    (void) state;
    
    struct DynamicArray* arr = create_dynamic_array(5);
    
    push_back(arr, 100);
    push_back(arr, 200);
    push_back(arr, 300);
    
    assert_int_equal(set_at(arr, 1, 999), 0);
    assert_int_equal(get_at(arr, 1), 999);
    
    destroy_dynamic_array(arr);
}

static void test_set_at_invalid_index(void **state) {
    (void) state;
    
    struct DynamicArray* arr = create_dynamic_array(5);
    
    push_back(arr, 100);
    
    assert_int_equal(set_at(arr, 1, 999), -1); // Out of bounds
    assert_int_equal(set_at(arr, 10, 999), -1); // Way out of bounds
    
    destroy_dynamic_array(arr);
}

static void test_get_size(void **state) {
    (void) state;
    
    struct DynamicArray* arr = create_dynamic_array(5);
    
    assert_int_equal(get_size(arr), 0);
    
    push_back(arr, 10);
    assert_int_equal(get_size(arr), 1);
    
    push_back(arr, 20);
    assert_int_equal(get_size(arr), 2);
    
    pop_back(arr);
    assert_int_equal(get_size(arr), 1);
    
    destroy_dynamic_array(arr);
}

static void test_null_pointer_handling(void **state) {
    (void) state;
    
    // Test all functions with NULL pointer
    assert_int_equal(push_back(NULL, 10), -1);
    assert_int_equal(pop_back(NULL), 0);
    assert_int_equal(get_at(NULL, 0), 0);
    assert_int_equal(set_at(NULL, 0, 10), -1);
    assert_int_equal(get_size(NULL), 0);
    
    // destroy_dynamic_array should handle NULL gracefully
    destroy_dynamic_array(NULL);
}

static void test_large_operations(void **state) {
    (void) state;
    
    struct DynamicArray* arr = create_dynamic_array(1);
    
    // Add many elements to test multiple resizes
    for (int i = 0; i < 1000; i++) {
        assert_int_equal(push_back(arr, i), 0);
    }
    
    assert_int_equal(get_size(arr), 1000);
    
    // Verify all elements
    for (int i = 0; i < 1000; i++) {
        assert_int_equal(get_at(arr, i), i);
    }
    
    // Remove all elements
    for (int i = 999; i >= 0; i--) {
        assert_int_equal(pop_back(arr), i);
    }
    
    assert_int_equal(get_size(arr), 0);
    
    destroy_dynamic_array(arr);
}

static void test_mixed_operations(void **state) {
    (void) state;
    
    struct DynamicArray* arr = create_dynamic_array(2);
    
    // Mix push and pop operations
    push_back(arr, 10);
    push_back(arr, 20);
    push_back(arr, 30);
    
    assert_int_equal(pop_back(arr), 30);
    assert_int_equal(get_at(arr, 1), 20);
    
    push_back(arr, 40);
    assert_int_equal(get_size(arr), 3);
    
    assert_int_equal(set_at(arr, 0, 99), 0);
    assert_int_equal(get_at(arr, 0), 99);
    
    destroy_dynamic_array(arr);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_create_dynamic_array_basic),
        cmocka_unit_test(test_create_dynamic_array_zero_capacity),
        cmocka_unit_test(test_push_back_basic),
        cmocka_unit_test(test_push_back_resize),
        cmocka_unit_test(test_pop_back_basic),
        cmocka_unit_test(test_pop_back_empty),
        cmocka_unit_test(test_get_at_basic),
        cmocka_unit_test(test_get_at_invalid_index),
        cmocka_unit_test(test_set_at_basic),
        cmocka_unit_test(test_set_at_invalid_index),
        cmocka_unit_test(test_get_size),
        cmocka_unit_test(test_null_pointer_handling),
        cmocka_unit_test(test_large_operations),
        cmocka_unit_test(test_mixed_operations),
    };
    
    return cmocka_run_group_tests(tests, NULL, NULL);
}

