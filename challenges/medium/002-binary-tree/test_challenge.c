#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>
#include <stdlib.h>

#include "challenge.h"

static void test_create_binary_tree(void **state) {
    (void) state;
    
    struct BinaryTree* tree = create_binary_tree();
    
    assert_non_null(tree);
    assert_null(tree->root);
    assert_int_equal(tree->size, 0);
    
    destroy_binary_tree(tree);
}

static void test_is_empty(void **state) {
    (void) state;
    
    struct BinaryTree* tree = create_binary_tree();
    
    assert_int_equal(is_empty(tree), 1);
    
    insert(tree, 50);
    assert_int_equal(is_empty(tree), 0);
    
    destroy_binary_tree(tree);
}

static void test_insert_single(void **state) {
    (void) state;
    
    struct BinaryTree* tree = create_binary_tree();
    
    assert_int_equal(insert(tree, 50), 0);
    assert_non_null(tree->root);
    assert_int_equal(tree->root->data, 50);
    assert_int_equal(tree->size, 1);
    
    destroy_binary_tree(tree);
}

static void test_insert_multiple(void **state) {
    (void) state;
    
    struct BinaryTree* tree = create_binary_tree();
    
    insert(tree, 50);
    insert(tree, 30);
    insert(tree, 70);
    insert(tree, 20);
    insert(tree, 40);
    
    assert_int_equal(tree->size, 5);
    assert_int_equal(tree->root->data, 50);
    assert_int_equal(tree->root->left->data, 30);
    assert_int_equal(tree->root->right->data, 70);
    
    destroy_binary_tree(tree);
}

static void test_insert_duplicate(void **state) {
    (void) state;
    
    struct BinaryTree* tree = create_binary_tree();
    
    insert(tree, 50);
    insert(tree, 30);
    insert(tree, 30); // Duplicate
    
    // Size should not increase for duplicate
    assert_int_equal(tree->size, 2);
    
    destroy_binary_tree(tree);
}

static void test_search_found(void **state) {
    (void) state;
    
    struct BinaryTree* tree = create_binary_tree();
    
    insert(tree, 50);
    insert(tree, 30);
    insert(tree, 70);
    insert(tree, 20);
    
    struct TreeNode* found = search(tree, 30);
    assert_non_null(found);
    assert_int_equal(found->data, 30);
    
    destroy_binary_tree(tree);
}

static void test_search_not_found(void **state) {
    (void) state;
    
    struct BinaryTree* tree = create_binary_tree();
    
    insert(tree, 50);
    insert(tree, 30);
    insert(tree, 70);
    
    struct TreeNode* found = search(tree, 100);
    assert_null(found);
    
    destroy_binary_tree(tree);
}

static void test_search_empty_tree(void **state) {
    (void) state;
    
    struct BinaryTree* tree = create_binary_tree();
    
    struct TreeNode* found = search(tree, 50);
    assert_null(found);
    
    destroy_binary_tree(tree);
}

static void test_get_tree_size(void **state) {
    (void) state;
    
    struct BinaryTree* tree = create_binary_tree();
    
    assert_int_equal(get_tree_size(tree), 0);
    
    insert(tree, 50);
    assert_int_equal(get_tree_size(tree), 1);
    
    insert(tree, 30);
    insert(tree, 70);
    assert_int_equal(get_tree_size(tree), 3);
    
    destroy_binary_tree(tree);
}

static void test_null_pointer_handling(void **state) {
    (void) state;
    
    assert_int_equal(insert(NULL, 50), -1);
    assert_null(search(NULL, 50));
    assert_int_equal(get_tree_size(NULL), 0);
    assert_int_equal(is_empty(NULL), -1);
    
    destroy_binary_tree(NULL);
}

static void test_large_tree(void **state) {
    (void) state;
    
    struct BinaryTree* tree = create_binary_tree();
    
    // Insert many values
    for (int i = 0; i < 100; i++) {
        insert(tree, i);
    }
    
    assert_int_equal(tree->size, 100);
    
    // Search for all values
    for (int i = 0; i < 100; i++) {
        struct TreeNode* found = search(tree, i);
        assert_non_null(found);
        assert_int_equal(found->data, i);
    }
    
    destroy_binary_tree(tree);
}

static void test_bst_property(void **state) {
    (void) state;
    
    struct BinaryTree* tree = create_binary_tree();
    
    insert(tree, 50);
    insert(tree, 30);
    insert(tree, 70);
    insert(tree, 20);
    insert(tree, 40);
    insert(tree, 60);
    insert(tree, 80);
    
    // Verify BST property
    assert_int_equal(tree->root->data, 50);
    assert_true(tree->root->left->data < tree->root->data);
    assert_true(tree->root->right->data > tree->root->data);
    
    destroy_binary_tree(tree);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_create_binary_tree),
        cmocka_unit_test(test_is_empty),
        cmocka_unit_test(test_insert_single),
        cmocka_unit_test(test_insert_multiple),
        cmocka_unit_test(test_insert_duplicate),
        cmocka_unit_test(test_search_found),
        cmocka_unit_test(test_search_not_found),
        cmocka_unit_test(test_search_empty_tree),
        cmocka_unit_test(test_get_tree_size),
        cmocka_unit_test(test_null_pointer_handling),
        cmocka_unit_test(test_large_tree),
        cmocka_unit_test(test_bst_property),
    };
    
    return cmocka_run_group_tests(tests, NULL, NULL);
}

