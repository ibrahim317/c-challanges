#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>
#include <stdio.h>

#include "challenge.h"

static int counter = 0;

static void simple_coroutine(void* arg) {
    (void) arg;
    counter = 1;
    coroutine_yield();
    counter = 2;
    coroutine_yield();
    counter = 3;
}

static void counting_coroutine(void* arg) {
    int* ptr = (int*)arg;
    for (int i = 0; i < 5; i++) {
        (*ptr)++;
        coroutine_yield();
    }
}

static void test_create_coroutine(void **state) {
    (void) state;
    
    struct Coroutine* co = coroutine_create(simple_coroutine, NULL, 4096);
    
    assert_non_null(co);
    assert_int_equal(coroutine_status(co), CO_STATUS_SUSPENDED);
    
    coroutine_destroy(co);
}

static void test_resume_and_yield(void **state) {
    (void) state;
    
    counter = 0;
    struct Coroutine* co = coroutine_create(simple_coroutine, NULL, 4096);
    
    coroutine_resume(co);
    assert_int_equal(counter, 1);
    
    coroutine_resume(co);
    assert_int_equal(counter, 2);
    
    coroutine_resume(co);
    assert_int_equal(counter, 3);
    
    assert_int_equal(coroutine_is_finished(co), 1);
    
    coroutine_destroy(co);
}

static void test_coroutine_with_argument(void **state) {
    (void) state;
    
    int count = 0;
    struct Coroutine* co = coroutine_create(counting_coroutine, &count, 4096);
    
    for (int i = 0; i < 5; i++) {
        coroutine_resume(co);
        assert_int_equal(count, i + 1);
    }
    
    assert_int_equal(coroutine_is_finished(co), 1);
    
    coroutine_destroy(co);
}

static void test_coroutine_status(void **state) {
    (void) state;
    
    counter = 0;
    struct Coroutine* co = coroutine_create(simple_coroutine, NULL, 4096);
    
    assert_int_equal(coroutine_status(co), CO_STATUS_SUSPENDED);
    
    coroutine_resume(co);
    assert_int_equal(coroutine_status(co), CO_STATUS_SUSPENDED);
    
    coroutine_resume(co);
    coroutine_resume(co);
    
    assert_int_equal(coroutine_status(co), CO_STATUS_FINISHED);
    
    coroutine_destroy(co);
}

static void test_null_handling(void **state) {
    (void) state;
    
    assert_int_equal(coroutine_resume(NULL), -1);
    assert_int_equal(coroutine_status(NULL), -1);
    assert_int_equal(coroutine_is_finished(NULL), -1);
    
    coroutine_destroy(NULL);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_create_coroutine),
        cmocka_unit_test(test_resume_and_yield),
        cmocka_unit_test(test_coroutine_with_argument),
        cmocka_unit_test(test_coroutine_status),
        cmocka_unit_test(test_null_handling),
    };
    
    return cmocka_run_group_tests(tests, NULL, NULL);
}

