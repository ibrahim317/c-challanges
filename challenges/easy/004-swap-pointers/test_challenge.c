#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>

#include "challenge.h"

static void test_swap_pointers_basic(void **state) {
    (void) state;
    
    int x = 10;
    int y = 20;
    
    swap_pointers(&x, &y);
    
    assert_int_equal(x, 20);
    assert_int_equal(y, 10);
}

static void test_swap_pointers_negative(void **state) {
    (void) state;
    
    int a = -5;
    int b = -15;
    
    swap_pointers(&a, &b);
    
    assert_int_equal(a, -15);
    assert_int_equal(b, -5);
}

static void test_swap_pointers_mixed(void **state) {
    (void) state;
    
    int x = -100;
    int y = 50;
    
    swap_pointers(&x, &y);
    
    assert_int_equal(x, 50);
    assert_int_equal(y, -100);
}

static void test_swap_pointers_zero(void **state) {
    (void) state;
    
    int a = 0;
    int b = 42;
    
    swap_pointers(&a, &b);
    
    assert_int_equal(a, 42);
    assert_int_equal(b, 0);
}

static void test_swap_pointers_both_zero(void **state) {
    (void) state;
    
    int x = 0;
    int y = 0;
    
    swap_pointers(&x, &y);
    
    assert_int_equal(x, 0);
    assert_int_equal(y, 0);
}

static void test_swap_pointers_same_value(void **state) {
    (void) state;
    
    int a = 100;
    int b = 100;
    
    swap_pointers(&a, &b);
    
    assert_int_equal(a, 100);
    assert_int_equal(b, 100);
}

static void test_swap_pointers_large_numbers(void **state) {
    (void) state;
    
    int x = 1000000;
    int y = -1000000;
    
    swap_pointers(&x, &y);
    
    assert_int_equal(x, -1000000);
    assert_int_equal(y, 1000000);
}

static void test_swap_pointers_null_first(void **state) {
    (void) state;
    
    int x = 10;
    int y = 20;
    
    // This should not crash
    swap_pointers(NULL, &y);
    
    // Values should remain unchanged
    assert_int_equal(x, 10);
    assert_int_equal(y, 20);
}

static void test_swap_pointers_null_second(void **state) {
    (void) state;
    
    int x = 10;
    int y = 20;
    
    // This should not crash
    swap_pointers(&x, NULL);
    
    // Values should remain unchanged
    assert_int_equal(x, 10);
    assert_int_equal(y, 20);
}

static void test_swap_pointers_both_null(void **state) {
    (void) state;
    
    // This should not crash
    swap_pointers(NULL, NULL);
    
    // If we get here, the test passes
}

static void test_swap_pointers_same_pointer(void **state) {
    (void) state;
    
    int x = 42;
    
    // Swapping a pointer with itself should not crash
    swap_pointers(&x, &x);
    
    // Value should remain the same
    assert_int_equal(x, 42);
}

static void test_swap_pointers_double_swap(void **state) {
    (void) state;
    
    int x = 10;
    int y = 20;
    
    swap_pointers(&x, &y);
    assert_int_equal(x, 20);
    assert_int_equal(y, 10);
    
    swap_pointers(&x, &y);
    assert_int_equal(x, 10);
    assert_int_equal(y, 20);
}

static void test_swap_pointers_max_int(void **state) {
    (void) state;
    
    int a = 2147483647; // INT_MAX
    int b = -2147483648; // INT_MIN
    
    swap_pointers(&a, &b);
    
    assert_int_equal(a, -2147483648);
    assert_int_equal(b, 2147483647);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_swap_pointers_basic),
        cmocka_unit_test(test_swap_pointers_negative),
        cmocka_unit_test(test_swap_pointers_mixed),
        cmocka_unit_test(test_swap_pointers_zero),
        cmocka_unit_test(test_swap_pointers_both_zero),
        cmocka_unit_test(test_swap_pointers_same_value),
        cmocka_unit_test(test_swap_pointers_large_numbers),
        cmocka_unit_test(test_swap_pointers_null_first),
        cmocka_unit_test(test_swap_pointers_null_second),
        cmocka_unit_test(test_swap_pointers_both_null),
        cmocka_unit_test(test_swap_pointers_same_pointer),
        cmocka_unit_test(test_swap_pointers_double_swap),
        cmocka_unit_test(test_swap_pointers_max_int),
    };
    
    return cmocka_run_group_tests(tests, NULL, NULL);
}

