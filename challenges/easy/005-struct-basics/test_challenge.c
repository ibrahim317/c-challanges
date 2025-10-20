#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>
#include <stdlib.h>

#include "challenge.h"

static void test_create_point_basic(void **state) {
    (void) state;
    
    struct Point* p = create_point(10, 20);
    
    assert_non_null(p);
    assert_int_equal(p->x, 10);
    assert_int_equal(p->y, 20);
    
    free(p);
}

static void test_create_point_origin(void **state) {
    (void) state;
    
    struct Point* p = create_point(0, 0);
    
    assert_non_null(p);
    assert_int_equal(p->x, 0);
    assert_int_equal(p->y, 0);
    
    free(p);
}

static void test_create_point_negative(void **state) {
    (void) state;
    
    struct Point* p = create_point(-5, -10);
    
    assert_non_null(p);
    assert_int_equal(p->x, -5);
    assert_int_equal(p->y, -10);
    
    free(p);
}

static void test_create_point_mixed(void **state) {
    (void) state;
    
    struct Point* p = create_point(-100, 50);
    
    assert_non_null(p);
    assert_int_equal(p->x, -100);
    assert_int_equal(p->y, 50);
    
    free(p);
}

static void test_create_point_large_coordinates(void **state) {
    (void) state;
    
    struct Point* p = create_point(1000000, -1000000);
    
    assert_non_null(p);
    assert_int_equal(p->x, 1000000);
    assert_int_equal(p->y, -1000000);
    
    free(p);
}

static void test_create_point_max_int(void **state) {
    (void) state;
    
    struct Point* p = create_point(2147483647, -2147483648);
    
    assert_non_null(p);
    assert_int_equal(p->x, 2147483647);
    assert_int_equal(p->y, -2147483648);
    
    free(p);
}

static void test_create_multiple_points(void **state) {
    (void) state;
    
    struct Point* p1 = create_point(1, 2);
    struct Point* p2 = create_point(3, 4);
    struct Point* p3 = create_point(5, 6);
    
    assert_non_null(p1);
    assert_non_null(p2);
    assert_non_null(p3);
    
    assert_int_equal(p1->x, 1);
    assert_int_equal(p1->y, 2);
    assert_int_equal(p2->x, 3);
    assert_int_equal(p2->y, 4);
    assert_int_equal(p3->x, 5);
    assert_int_equal(p3->y, 6);
    
    free(p1);
    free(p2);
    free(p3);
}

static void test_create_point_independence(void **state) {
    (void) state;
    
    struct Point* p1 = create_point(100, 200);
    struct Point* p2 = create_point(300, 400);
    
    assert_non_null(p1);
    assert_non_null(p2);
    
    // Verify points are independent
    assert_int_equal(p1->x, 100);
    assert_int_equal(p1->y, 200);
    assert_int_equal(p2->x, 300);
    assert_int_equal(p2->y, 400);
    
    // Modifying one point should not affect the other
    p1->x = 999;
    p1->y = 888;
    assert_int_equal(p1->x, 999);
    assert_int_equal(p1->y, 888);
    assert_int_equal(p2->x, 300);
    assert_int_equal(p2->y, 400);
    
    free(p1);
    free(p2);
}

static void test_create_point_memory_layout(void **state) {
    (void) state;
    
    struct Point* p = create_point(42, 24);
    
    assert_non_null(p);
    
    // Verify the structure layout
    assert_int_equal(p->x, 42);
    assert_int_equal(p->y, 24);
    
    // Verify we can access fields directly
    assert_int_equal((*p).x, 42);
    assert_int_equal((*p).y, 24);
    
    free(p);
}

static void test_create_point_zero_coordinates(void **state) {
    (void) state;
    
    struct Point* p = create_point(0, 0);
    
    assert_non_null(p);
    assert_int_equal(p->x, 0);
    assert_int_equal(p->y, 0);
    
    free(p);
}

static void test_create_point_quadrant_points(void **state) {
    (void) state;
    
    // Test points in different quadrants
    struct Point* q1 = create_point(10, 10);   // First quadrant
    struct Point* q2 = create_point(-10, 10);  // Second quadrant
    struct Point* q3 = create_point(-10, -10); // Third quadrant
    struct Point* q4 = create_point(10, -10);  // Fourth quadrant
    
    assert_non_null(q1);
    assert_non_null(q2);
    assert_non_null(q3);
    assert_non_null(q4);
    
    assert_int_equal(q1->x, 10);
    assert_int_equal(q1->y, 10);
    assert_int_equal(q2->x, -10);
    assert_int_equal(q2->y, 10);
    assert_int_equal(q3->x, -10);
    assert_int_equal(q3->y, -10);
    assert_int_equal(q4->x, 10);
    assert_int_equal(q4->y, -10);
    
    free(q1);
    free(q2);
    free(q3);
    free(q4);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_create_point_basic),
        cmocka_unit_test(test_create_point_origin),
        cmocka_unit_test(test_create_point_negative),
        cmocka_unit_test(test_create_point_mixed),
        cmocka_unit_test(test_create_point_large_coordinates),
        cmocka_unit_test(test_create_point_max_int),
        cmocka_unit_test(test_create_multiple_points),
        cmocka_unit_test(test_create_point_independence),
        cmocka_unit_test(test_create_point_memory_layout),
        cmocka_unit_test(test_create_point_zero_coordinates),
        cmocka_unit_test(test_create_point_quadrant_points),
    };
    
    return cmocka_run_group_tests(tests, NULL, NULL);
}

