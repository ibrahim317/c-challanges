#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>
#include <string.h>

#include "challenge.h"

static int setup(void **state) {
    (void) state;
    allocator_init(4096);
    return 0;
}

static int teardown(void **state) {
    (void) state;
    allocator_destroy();
    return 0;
}

static void test_basic_malloc(void **state) {
    (void) state;
    
    void* ptr = my_malloc(100);
    assert_non_null(ptr);
    
    my_free(ptr);
}

static void test_multiple_allocs(void **state) {
    (void) state;
    
    void* ptr1 = my_malloc(50);
    void* ptr2 = my_malloc(100);
    void* ptr3 = my_malloc(75);
    
    assert_non_null(ptr1);
    assert_non_null(ptr2);
    assert_non_null(ptr3);
    
    my_free(ptr1);
    my_free(ptr2);
    my_free(ptr3);
}

static void test_realloc(void **state) {
    (void) state;
    
    void* ptr = my_malloc(100);
    assert_non_null(ptr);
    
    memset(ptr, 0xAB, 100);
    
    void* new_ptr = my_realloc(ptr, 200);
    assert_non_null(new_ptr);
    
    my_free(new_ptr);
}

static void test_free_and_reuse(void **state) {
    (void) state;
    
    void* ptr1 = my_malloc(100);
    my_free(ptr1);
    
    void* ptr2 = my_malloc(50);
    assert_non_null(ptr2);
    
    my_free(ptr2);
}

static void test_zero_size_malloc(void **state) {
    (void) state;
    
    void* ptr = my_malloc(0);
    // Implementation defined: can return NULL or valid pointer
    
    if (ptr) {
        my_free(ptr);
    }
}

static void test_null_free(void **state) {
    (void) state;
    
    // Should not crash
    my_free(NULL);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup_teardown(test_basic_malloc, setup, teardown),
        cmocka_unit_test_setup_teardown(test_multiple_allocs, setup, teardown),
        cmocka_unit_test_setup_teardown(test_realloc, setup, teardown),
        cmocka_unit_test_setup_teardown(test_free_and_reuse, setup, teardown),
        cmocka_unit_test_setup_teardown(test_zero_size_malloc, setup, teardown),
        cmocka_unit_test_setup_teardown(test_null_free, setup, teardown),
    };
    
    return cmocka_run_group_tests(tests, NULL, NULL);
}

