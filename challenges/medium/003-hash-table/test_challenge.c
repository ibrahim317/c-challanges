#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>
#include <string.h>

#include "challenge.h"

static void test_create_hash_table(void **state) {
    (void) state;
    struct HashTable* table = create_hash_table();
    assert_non_null(table);
    assert_int_equal(hash_size(table), 0);
    destroy_hash_table(table);
}

static void test_hash_put_and_get(void **state) {
    (void) state;
    struct HashTable* table = create_hash_table();
    
    hash_put(table, "key1", 100);
    int found;
    int value = hash_get(table, "key1", &found);
    assert_int_equal(found, 1);
    assert_int_equal(value, 100);
    
    destroy_hash_table(table);
}

static void test_hash_contains(void **state) {
    (void) state;
    struct HashTable* table = create_hash_table();
    
    hash_put(table, "test", 42);
    assert_int_equal(hash_contains(table, "test"), 1);
    assert_int_equal(hash_contains(table, "missing"), 0);
    
    destroy_hash_table(table);
}

static void test_hash_remove(void **state) {
    (void) state;
    struct HashTable* table = create_hash_table();
    
    hash_put(table, "key1", 100);
    assert_int_equal(hash_remove(table, "key1"), 0);
    assert_int_equal(hash_contains(table, "key1"), 0);
    
    destroy_hash_table(table);
}

static void test_hash_update(void **state) {
    (void) state;
    struct HashTable* table = create_hash_table();
    
    hash_put(table, "key1", 100);
    hash_put(table, "key1", 200);
    
    int found;
    int value = hash_get(table, "key1", &found);
    assert_int_equal(value, 200);
    assert_int_equal(hash_size(table), 1);
    
    destroy_hash_table(table);
}

static void test_multiple_entries(void **state) {
    (void) state;
    struct HashTable* table = create_hash_table();
    
    hash_put(table, "a", 1);
    hash_put(table, "b", 2);
    hash_put(table, "c", 3);
    
    assert_int_equal(hash_size(table), 3);
    
    int found;
    assert_int_equal(hash_get(table, "a", &found), 1);
    assert_int_equal(hash_get(table, "b", &found), 2);
    assert_int_equal(hash_get(table, "c", &found), 3);
    
    destroy_hash_table(table);
}

static void test_null_handling(void **state) {
    (void) state;
    
    assert_int_equal(hash_put(NULL, "key", 1), -1);
    assert_int_equal(hash_remove(NULL, "key"), -1);
    assert_int_equal(hash_contains(NULL, "key"), 0);
    assert_int_equal(hash_size(NULL), 0);
    
    destroy_hash_table(NULL);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_create_hash_table),
        cmocka_unit_test(test_hash_put_and_get),
        cmocka_unit_test(test_hash_contains),
        cmocka_unit_test(test_hash_remove),
        cmocka_unit_test(test_hash_update),
        cmocka_unit_test(test_multiple_entries),
        cmocka_unit_test(test_null_handling),
    };
    
    return cmocka_run_group_tests(tests, NULL, NULL);
}

