#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>
#include <stdlib.h>

#include "challenge.h"

static void test_create_node_basic(void **state) {
    (void) state;
    
    struct Node* node = create_node(42);
    
    assert_non_null(node);
    assert_int_equal(node->data, 42);
    assert_null(node->next);
    
    free(node);
}

static void test_create_node_zero(void **state) {
    (void) state;
    
    struct Node* node = create_node(0);
    
    assert_non_null(node);
    assert_int_equal(node->data, 0);
    assert_null(node->next);
    
    free(node);
}

static void test_create_node_negative(void **state) {
    (void) state;
    
    struct Node* node = create_node(-100);
    
    assert_non_null(node);
    assert_int_equal(node->data, -100);
    assert_null(node->next);
    
    free(node);
}

static void test_create_node_large_positive(void **state) {
    (void) state;
    
    struct Node* node = create_node(1000000);
    
    assert_non_null(node);
    assert_int_equal(node->data, 1000000);
    assert_null(node->next);
    
    free(node);
}

static void test_create_node_large_negative(void **state) {
    (void) state;
    
    struct Node* node = create_node(-1000000);
    
    assert_non_null(node);
    assert_int_equal(node->data, -1000000);
    assert_null(node->next);
    
    free(node);
}

static void test_create_node_max_int(void **state) {
    (void) state;
    
    struct Node* node = create_node(2147483647); // INT_MAX
    
    assert_non_null(node);
    assert_int_equal(node->data, 2147483647);
    assert_null(node->next);
    
    free(node);
}

static void test_create_node_min_int(void **state) {
    (void) state;
    
    struct Node* node = create_node(-2147483648); // INT_MIN
    
    assert_non_null(node);
    assert_int_equal(node->data, -2147483648);
    assert_null(node->next);
    
    free(node);
}

static void test_create_multiple_nodes(void **state) {
    (void) state;
    
    struct Node* node1 = create_node(1);
    struct Node* node2 = create_node(2);
    struct Node* node3 = create_node(3);
    
    assert_non_null(node1);
    assert_non_null(node2);
    assert_non_null(node3);
    
    assert_int_equal(node1->data, 1);
    assert_int_equal(node2->data, 2);
    assert_int_equal(node3->data, 3);
    
    assert_null(node1->next);
    assert_null(node2->next);
    assert_null(node3->next);
    
    free(node1);
    free(node2);
    free(node3);
}

static void test_create_node_independence(void **state) {
    (void) state;
    
    struct Node* node1 = create_node(100);
    struct Node* node2 = create_node(200);
    
    assert_non_null(node1);
    assert_non_null(node2);
    
    // Verify nodes are independent
    assert_int_equal(node1->data, 100);
    assert_int_equal(node2->data, 200);
    
    // Modifying one node should not affect the other
    node1->data = 999;
    assert_int_equal(node1->data, 999);
    assert_int_equal(node2->data, 200);
    
    free(node1);
    free(node2);
}

static void test_create_node_memory_layout(void **state) {
    (void) state;
    
    struct Node* node = create_node(42);
    
    assert_non_null(node);
    
    // Verify the structure layout
    assert_int_equal(node->data, 42);
    assert_null(node->next);
    
    // Verify we can access the data field directly
    assert_int_equal((*node).data, 42);
    
    free(node);
}

static void test_create_node_zero_size(void **state) {
    (void) state;
    
    // This test ensures that even with a data value of 0,
    // the node is properly created
    struct Node* node = create_node(0);
    
    assert_non_null(node);
    assert_int_equal(node->data, 0);
    assert_null(node->next);
    
    free(node);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_create_node_basic),
        cmocka_unit_test(test_create_node_zero),
        cmocka_unit_test(test_create_node_negative),
        cmocka_unit_test(test_create_node_large_positive),
        cmocka_unit_test(test_create_node_large_negative),
        cmocka_unit_test(test_create_node_max_int),
        cmocka_unit_test(test_create_node_min_int),
        cmocka_unit_test(test_create_multiple_nodes),
        cmocka_unit_test(test_create_node_independence),
        cmocka_unit_test(test_create_node_memory_layout),
        cmocka_unit_test(test_create_node_zero_size),
    };
    
    return cmocka_run_group_tests(tests, NULL, NULL);
}

