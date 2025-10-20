#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>
#include <string.h>
#include <stdlib.h>

#include "challenge.h"

static void test_create_generic_list(void **state) {
    (void) state;
    
    struct GenericList* list = create_generic_list();
    assert_non_null(list);
    assert_int_equal(list_size(list), 0);
    
    destroy_generic_list(list);
}

static void test_push_front_int(void **state) {
    (void) state;
    
    struct GenericList* list = create_generic_list();
    
    int x = 42;
    list_push_front(list, &x, sizeof(int));
    
    assert_int_equal(list_size(list), 1);
    
    destroy_generic_list(list);
}

static void test_pop_front(void **state) {
    (void) state;
    
    struct GenericList* list = create_generic_list();
    
    int x = 100;
    list_push_front(list, &x, sizeof(int));
    
    size_t data_size;
    void* data = list_pop_front(list, &data_size);
    
    assert_non_null(data);
    assert_int_equal(data_size, sizeof(int));
    assert_int_equal(*(int*)data, 100);
    
    free(data);
    destroy_generic_list(list);
}

static void test_multiple_types(void **state) {
    (void) state;
    
    struct GenericList* list = create_generic_list();
    
    int x = 42;
    double y = 3.14;
    char z = 'A';
    
    list_push_front(list, &z, sizeof(char));
    list_push_front(list, &y, sizeof(double));
    list_push_front(list, &x, sizeof(int));
    
    assert_int_equal(list_size(list), 3);
    
    destroy_generic_list(list);
}

static void test_list_get(void **state) {
    (void) state;
    
    struct GenericList* list = create_generic_list();
    
    int a = 10, b = 20, c = 30;
    list_push_front(list, &c, sizeof(int));
    list_push_front(list, &b, sizeof(int));
    list_push_front(list, &a, sizeof(int));
    
    size_t size;
    void* data = list_get(list, 1, &size);
    assert_non_null(data);
    assert_int_equal(*(int*)data, 20);
    
    destroy_generic_list(list);
}

static void test_null_handling(void **state) {
    (void) state;
    
    assert_int_equal(list_push_front(NULL, NULL, 0), -1);
    assert_null(list_pop_front(NULL, NULL));
    assert_int_equal(list_size(NULL), 0);
    
    destroy_generic_list(NULL);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_create_generic_list),
        cmocka_unit_test(test_push_front_int),
        cmocka_unit_test(test_pop_front),
        cmocka_unit_test(test_multiple_types),
        cmocka_unit_test(test_list_get),
        cmocka_unit_test(test_null_handling),
    };
    
    return cmocka_run_group_tests(tests, NULL, NULL);
}

