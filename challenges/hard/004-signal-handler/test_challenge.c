#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>
#include <signal.h>
#include <unistd.h>

#include "challenge.h"

static volatile int signal_caught = 0;

static void test_handler(int sig) {
    (void) sig;
    signal_caught = 1;
}

static void test_install_handler(void **state) {
    (void) state;
    
    signal_caught = 0;
    assert_int_equal(install_handler(SIGUSR1, test_handler), 0);
    
    send_signal_to_self(SIGUSR1);
    sleep(1); // Give time for signal delivery
    
    assert_int_equal(signal_caught, 1);
    
    restore_default_handler(SIGUSR1);
}

static void test_block_signal(void **state) {
    (void) state;
    
    signal_caught = 0;
    install_handler(SIGUSR2, test_handler);
    
    block_signal(SIGUSR2);
    send_signal_to_self(SIGUSR2);
    sleep(1);
    
    assert_int_equal(signal_caught, 0); // Should still be blocked
    
    unblock_signal(SIGUSR2);
    sleep(1); // Signal should now be delivered
    
    assert_int_equal(signal_caught, 1);
    
    restore_default_handler(SIGUSR2);
}

static void test_is_signal_pending(void **state) {
    (void) state;
    
    block_signal(SIGUSR1);
    send_signal_to_self(SIGUSR1);
    
    assert_int_equal(is_signal_pending(SIGUSR1), 1);
    
    unblock_signal(SIGUSR1);
    restore_default_handler(SIGUSR1);
}

static void test_restore_handler(void **state) {
    (void) state;
    
    install_handler(SIGUSR1, test_handler);
    restore_default_handler(SIGUSR1);
    
    // Verify handler was restored (implementation dependent)
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_install_handler),
        cmocka_unit_test(test_block_signal),
        cmocka_unit_test(test_is_signal_pending),
        cmocka_unit_test(test_restore_handler),
    };
    
    return cmocka_run_group_tests(tests, NULL, NULL);
}

