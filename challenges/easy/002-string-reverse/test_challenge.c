#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>
#include <string.h>

#include "challenge.h"

static void test_string_reverse_basic(void **state) {
    (void) state;
    
    char str[] = "hello";
    string_reverse(str);
    assert_string_equal(str, "olleh");
}

static void test_string_reverse_empty(void **state) {
    (void) state;
    
    char str[] = "";
    string_reverse(str);
    assert_string_equal(str, "");
}

static void test_string_reverse_single_char(void **state) {
    (void) state;
    
    char str[] = "a";
    string_reverse(str);
    assert_string_equal(str, "a");
}

static void test_string_reverse_two_chars(void **state) {
    (void) state;
    
    char str[] = "ab";
    string_reverse(str);
    assert_string_equal(str, "ba");
}

static void test_string_reverse_palindrome(void **state) {
    (void) state;
    
    char str[] = "racecar";
    string_reverse(str);
    assert_string_equal(str, "racecar");
}

static void test_string_reverse_numbers(void **state) {
    (void) state;
    
    char str[] = "12345";
    string_reverse(str);
    assert_string_equal(str, "54321");
}

static void test_string_reverse_mixed_chars(void **state) {
    (void) state;
    
    char str[] = "aBc123!@#";
    string_reverse(str);
    assert_string_equal(str, "#@!321cBa");
}

static void test_string_reverse_whitespace(void **state) {
    (void) state;
    
    char str[] = "hello world";
    string_reverse(str);
    assert_string_equal(str, "dlrow olleh");
}

static void test_string_reverse_newline(void **state) {
    (void) state;
    
    char str[] = "line\n";
    string_reverse(str);
    assert_string_equal(str, "\nenil");
}

static void test_string_reverse_null_pointer(void **state) {
    (void) state;
    
    // This should not crash
    string_reverse(NULL);
    // If we get here, the test passes
}

static void test_string_reverse_long_string(void **state) {
    (void) state;
    
    char str[] = "abcdefghijklmnopqrstuvwxyz";
    string_reverse(str);
    assert_string_equal(str, "zyxwvutsrqponmlkjihgfedcba");
}

static void test_string_reverse_preserves_null_terminator(void **state) {
    (void) state;
    
    char str[] = "test";
    size_t original_length = strlen(str);
    
    string_reverse(str);
    
    // Check that string is still null-terminated
    assert_int_equal(strlen(str), original_length);
    assert_string_equal(str, "tset");
}

static void test_string_reverse_double_reverse(void **state) {
    (void) state;
    
    char str[] = "original";
    char original[] = "original";
    
    string_reverse(str);
    string_reverse(str);
    
    // Double reverse should give us back the original
    assert_string_equal(str, original);
}

static void test_string_reverse_unicode_safe(void **state) {
    (void) state;
    
    // Test with ASCII characters that might be problematic
    char str[] = "!@#$%^&*()";
    string_reverse(str);
    assert_string_equal(str, ")(*&^%$#@!");
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_string_reverse_basic),
        cmocka_unit_test(test_string_reverse_empty),
        cmocka_unit_test(test_string_reverse_single_char),
        cmocka_unit_test(test_string_reverse_two_chars),
        cmocka_unit_test(test_string_reverse_palindrome),
        cmocka_unit_test(test_string_reverse_numbers),
        cmocka_unit_test(test_string_reverse_mixed_chars),
        cmocka_unit_test(test_string_reverse_whitespace),
        cmocka_unit_test(test_string_reverse_newline),
        cmocka_unit_test(test_string_reverse_null_pointer),
        cmocka_unit_test(test_string_reverse_long_string),
        cmocka_unit_test(test_string_reverse_preserves_null_terminator),
        cmocka_unit_test(test_string_reverse_double_reverse),
        cmocka_unit_test(test_string_reverse_unicode_safe),
    };
    
    return cmocka_run_group_tests(tests, NULL, NULL);
}

