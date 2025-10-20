#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>
#include <stdlib.h>

#include "challenge.h"

static int setup(void **state) {
    (void) state;
    debug_init();
    return 0;
}

static int teardown(void **state) {
    (void) state;
    debug_shutdown();
    return 0;
}

static void test_basic_allocation(void **state) {
    (void) state;
    
    void* ptr = debug_malloc(100, "test.c", 10);
    assert_non_null(ptr);
    assert_int_equal(debug_get_allocation_count(), 1);
    assert_true(debug_get_allocated_bytes() >= 100);
    
    debug_free(ptr, "test.c", 11);
    assert_int_equal(debug_get_allocation_count(), 0);
}

static void test_multiple_allocations(void **state) {
    (void) state;
    
    void* ptr1 = debug_malloc(50, "test.c", 20);
    void* ptr2 = debug_malloc(100, "test.c", 21);
    void* ptr3 = debug_malloc(150, "test.c", 22);
    
    assert_int_equal(debug_get_allocation_count(), 3);
    
    debug_free(ptr2, "test.c", 25);
    assert_int_equal(debug_get_allocation_count(), 2);
    
    debug_free(ptr1, "test.c", 26);
    debug_free(ptr3, "test.c", 27);
    assert_int_equal(debug_get_allocation_count(), 0);
}

static void test_leak_detection(void **state) {
    (void) state;
    
    void* ptr = debug_malloc(100, "test.c", 30);
    (void) ptr;
    
    // Intentionally not freeing ptr
    assert_int_equal(debug_check_leaks(), 1); // Leak detected
}

static void test_no_leaks(void **state) {
    (void) state;
    
    void* ptr = debug_malloc(100, "test.c", 40);
    debug_free(ptr, "test.c", 41);
    
    assert_int_equal(debug_check_leaks(), 0); // No leaks
}

static void test_null_free(void **state) {
    (void) state;
    
    // Should not crash
    debug_free(NULL, "test.c", 50);
}

static void test_allocated_bytes(void **state) {
    (void) state;
    
    void* ptr1 = debug_malloc(100, "test.c", 60);
    void* ptr2 = debug_malloc(200, "test.c", 61);
    
    size_t allocated = debug_get_allocated_bytes();
    assert_true(allocated >= 300);
    
    debug_free(ptr1, "test.c", 64);
    debug_free(ptr2, "test.c", 65);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup_teardown(test_basic_allocation, setup, teardown),
        cmocka_unit_test_setup_teardown(test_multiple_allocations, setup, teardown),
        cmocka_unit_test_setup_teardown(test_leak_detection, setup, teardown),
        cmocka_unit_test_setup_teardown(test_no_leaks, setup, teardown),
        cmocka_unit_test_setup_teardown(test_null_free, setup, teardown),
        cmocka_unit_test_setup_teardown(test_allocated_bytes, setup, teardown),
    };
    
    return cmocka_run_group_tests(tests, NULL, NULL);
}

