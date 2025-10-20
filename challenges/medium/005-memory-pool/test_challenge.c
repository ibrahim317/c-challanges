#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>
#include <string.h>

#include "challenge.h"

static void test_create_pool(void **state) {
    (void) state;
    struct MemoryPool* pool = create_pool(64, 10);
    
    assert_non_null(pool);
    assert_int_equal(pool_available(pool), 10);
    
    destroy_pool(pool);
}

static void test_pool_alloc(void **state) {
    (void) state;
    struct MemoryPool* pool = create_pool(64, 5);
    
    void* block1 = pool_alloc(pool);
    assert_non_null(block1);
    assert_int_equal(pool_available(pool), 4);
    
    void* block2 = pool_alloc(pool);
    assert_non_null(block2);
    assert_int_equal(pool_available(pool), 3);
    
    destroy_pool(pool);
}

static void test_pool_free(void **state) {
    (void) state;
    struct MemoryPool* pool = create_pool(64, 5);
    
    void* block = pool_alloc(pool);
    assert_int_equal(pool_available(pool), 4);
    
    pool_free(pool, block);
    assert_int_equal(pool_available(pool), 5);
    
    destroy_pool(pool);
}

static void test_pool_exhaustion(void **state) {
    (void) state;
    struct MemoryPool* pool = create_pool(32, 3);
    
    void* b1 = pool_alloc(pool);
    void* b2 = pool_alloc(pool);
    void* b3 = pool_alloc(pool);
    void* b4 = pool_alloc(pool);  // Should return NULL
    
    assert_non_null(b1);
    assert_non_null(b2);
    assert_non_null(b3);
    assert_null(b4);
    assert_int_equal(pool_available(pool), 0);
    
    destroy_pool(pool);
}

static void test_pool_reuse(void **state) {
    (void) state;
    struct MemoryPool* pool = create_pool(64, 3);
    
    void* block = pool_alloc(pool);
    pool_free(pool, block);
    
    void* reused = pool_alloc(pool);
    assert_non_null(reused);
    assert_int_equal(pool_available(pool), 2);
    
    destroy_pool(pool);
}

static void test_null_handling(void **state) {
    (void) state;
    
    assert_null(pool_alloc(NULL));
    pool_free(NULL, (void*)0x1234);
    assert_int_equal(pool_available(NULL), 0);
    destroy_pool(NULL);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_create_pool),
        cmocka_unit_test(test_pool_alloc),
        cmocka_unit_test(test_pool_free),
        cmocka_unit_test(test_pool_exhaustion),
        cmocka_unit_test(test_pool_reuse),
        cmocka_unit_test(test_null_handling),
    };
    
    return cmocka_run_group_tests(tests, NULL, NULL);
}

