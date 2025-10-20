#include <stdlib.h>
#include <stdint.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

#include "challenge.h"

// Helper function to capture stdout
static char* capture_stdout(int (*func)(void)) {
    int pipe_fd[2];
    pid_t pid;
    char *output = NULL;
    ssize_t bytes_read;
    char buffer[1024];
    
    if (pipe(pipe_fd) == -1) {
        return NULL;
    }
    
    pid = fork();
    if (pid == -1) {
        close(pipe_fd[0]);
        close(pipe_fd[1]);
        return NULL;
    }
    
    if (pid == 0) {
        // Child process
        close(pipe_fd[0]);
        dup2(pipe_fd[1], STDOUT_FILENO);
        close(pipe_fd[1]);
        
        // Call the function
        func();
        exit(0);
    } else {
        // Parent process
        close(pipe_fd[1]);
        
        // Read output
        output = malloc(1024);
        if (output) {
            memset(output, 0, 1024);
            bytes_read = read(pipe_fd[0], output, 1023);
            if (bytes_read > 0) {
                output[bytes_read] = '\0';
            }
        }
        
        close(pipe_fd[0]);
        wait(NULL);
    }
    
    return output;
}

static void test_hello_world_output(void **state) {
    (void) state;
    
    char *output = capture_stdout(hello_world);
    
    assert_non_null(output);
    assert_string_equal(output, "Hello, World!\n");
    
    free(output);
}

static void test_hello_world_return_value(void **state) {
    (void) state;
    
    int result = hello_world();
    assert_int_equal(result, 14); // "Hello, World!\n" has 14 characters
}

static void test_hello_world_consistency(void **state) {
    (void) state;
    
    // Test multiple calls to ensure consistency
    for (int i = 0; i < 3; i++) {
        int result = hello_world();
        assert_int_equal(result, 14);
    }
}

static void test_hello_world_exact_output(void **state) {
    (void) state;
    
    char *output = capture_stdout(hello_world);
    
    assert_non_null(output);
    
    // Test exact length
    assert_int_equal(strlen(output), 14);
    
    // Test exact content
    assert_string_equal(output, "Hello, World!\n");
    
    // Test individual characters
    assert_int_equal(output[0], 'H');
    assert_int_equal(output[13], '\n');
    
    free(output);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_hello_world_output),
        cmocka_unit_test(test_hello_world_return_value),
        cmocka_unit_test(test_hello_world_consistency),
        cmocka_unit_test(test_hello_world_exact_output),
    };
    
    return cmocka_run_group_tests(tests, NULL, NULL);
}

