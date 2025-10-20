#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>
#include <stdlib.h>

#include "challenge.h"

static int ascending(int a, int b) { return a - b; }
static int descending(int a, int b) { return b - a; }
static int is_even(int x) { return x % 2 == 0; }
static int double_value(int x) { return x * 2; }

static int foreach_sum = 0;
static void sum_callback(int value, int index) {
    (void)index;
    foreach_sum += value;
}

static void test_sort_ascending(void **state) {
    (void) state;
    int arr[] = {5, 2, 8, 1, 9};
    sort_array(arr, 5, ascending);
    assert_int_equal(arr[0], 1);
    assert_int_equal(arr[1], 2);
    assert_int_equal(arr[2], 5);
    assert_int_equal(arr[3], 8);
    assert_int_equal(arr[4], 9);
}

static void test_sort_descending(void **state) {
    (void) state;
    int arr[] = {5, 2, 8, 1, 9};
    sort_array(arr, 5, descending);
    assert_int_equal(arr[0], 9);
    assert_int_equal(arr[4], 1);
}

static void test_foreach(void **state) {
    (void) state;
    int arr[] = {1, 2, 3, 4, 5};
    foreach_sum = 0;
    foreach(arr, 5, sum_callback);
    assert_int_equal(foreach_sum, 15);
}

static void test_filter(void **state) {
    (void) state;
    int arr[] = {1, 2, 3, 4, 5, 6};
    size_t out_size;
    int* result = filter(arr, 6, is_even, &out_size);
    
    assert_non_null(result);
    assert_int_equal(out_size, 3);
    assert_int_equal(result[0], 2);
    assert_int_equal(result[1], 4);
    assert_int_equal(result[2], 6);
    
    free(result);
}

static void test_map(void **state) {
    (void) state;
    int arr[] = {1, 2, 3, 4, 5};
    int* result = map(arr, 5, double_value);
    
    assert_non_null(result);
    assert_int_equal(result[0], 2);
    assert_int_equal(result[1], 4);
    assert_int_equal(result[2], 6);
    assert_int_equal(result[3], 8);
    assert_int_equal(result[4], 10);
    
    free(result);
}

static void test_null_handling(void **state) {
    (void) state;
    
    sort_array(NULL, 5, ascending);
    foreach(NULL, 5, sum_callback);
    
    size_t out_size;
    assert_null(filter(NULL, 5, is_even, &out_size));
    assert_null(map(NULL, 5, double_value));
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_sort_ascending),
        cmocka_unit_test(test_sort_descending),
        cmocka_unit_test(test_foreach),
        cmocka_unit_test(test_filter),
        cmocka_unit_test(test_map),
        cmocka_unit_test(test_null_handling),
    };
    
    return cmocka_run_group_tests(tests, NULL, NULL);
}

