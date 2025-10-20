#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>
#include <stdlib.h>

#include "challenge.h"

static void test_array_sum_basic(void **state) {
    (void) state;
    
    int arr[] = {1, 2, 3, 4, 5};
    int result = array_sum(arr, 5);
    assert_int_equal(result, 15);
}

static void test_array_sum_empty(void **state) {
    (void) state;
    
    int arr[] = {};
    int result = array_sum(arr, 0);
    assert_int_equal(result, 0);
}

static void test_array_sum_single_element(void **state) {
    (void) state;
    
    int arr[] = {42};
    int result = array_sum(arr, 1);
    assert_int_equal(result, 42);
}

static void test_array_sum_negative_numbers(void **state) {
    (void) state;
    
    int arr[] = {-5, -3, -1, 0, 1, 3, 5};
    int result = array_sum(arr, 7);
    assert_int_equal(result, 0);
}

static void test_array_sum_mixed_numbers(void **state) {
    (void) state;
    
    int arr[] = {-10, 5, -3, 8, -1};
    int result = array_sum(arr, 5);
    assert_int_equal(result, -1);
}

static void test_array_sum_large_numbers(void **state) {
    (void) state;
    
    int arr[] = {1000000, 2000000, 3000000};
    int result = array_sum(arr, 3);
    assert_int_equal(result, 6000000);
}

static void test_array_sum_null_pointer(void **state) {
    (void) state;
    
    int result = array_sum(NULL, 5);
    assert_int_equal(result, 0);
}

static void test_array_sum_zero_size(void **state) {
    (void) state;
    
    int arr[] = {1, 2, 3};
    int result = array_sum(arr, 0);
    assert_int_equal(result, 0);
}

static void test_array_sum_null_pointer_zero_size(void **state) {
    (void) state;
    
    int result = array_sum(NULL, 0);
    assert_int_equal(result, 0);
}

static void test_array_sum_does_not_modify_input(void **state) {
    (void) state;
    
    int arr[] = {1, 2, 3, 4, 5};
    int original[] = {1, 2, 3, 4, 5};
    
    array_sum(arr, 5);
    
    // Check that the array wasn't modified
    for (size_t i = 0; i < 5; i++) {
        assert_int_equal(arr[i], original[i]);
    }
}

static void test_array_sum_large_array(void **state) {
    (void) state;
    
    // Create a large array with known sum
    const size_t size = 1000;
    int *arr = malloc(size * sizeof(int));
    assert_non_null(arr);
    
    int expected_sum = 0;
    for (size_t i = 0; i < size; i++) {
        arr[i] = (int)(i + 1);
        expected_sum += (int)(i + 1);
    }
    
    int result = array_sum(arr, size);
    assert_int_equal(result, expected_sum);
    
    free(arr);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_array_sum_basic),
        cmocka_unit_test(test_array_sum_empty),
        cmocka_unit_test(test_array_sum_single_element),
        cmocka_unit_test(test_array_sum_negative_numbers),
        cmocka_unit_test(test_array_sum_mixed_numbers),
        cmocka_unit_test(test_array_sum_large_numbers),
        cmocka_unit_test(test_array_sum_null_pointer),
        cmocka_unit_test(test_array_sum_zero_size),
        cmocka_unit_test(test_array_sum_null_pointer_zero_size),
        cmocka_unit_test(test_array_sum_does_not_modify_input),
        cmocka_unit_test(test_array_sum_large_array),
    };
    
    return cmocka_run_group_tests(tests, NULL, NULL);
}

