# 004 - Signal Handler

## Description

Implement a signal handling system for Unix signals. Learn about process signals, signal handlers, and safe signal handling practices.

## Requirements

### Functions

```c
// Install a signal handler
int install_handler(int signum, void (*handler)(int));

// Block a signal
int block_signal(int signum);

// Unblock a signal
int unblock_signal(int signum);

// Send a signal to self
int send_signal_to_self(int signum);

// Check if signal is pending
int is_signal_pending(int signum);

// Restore default handler
int restore_default_handler(int signum);
```

## Examples

```c
void my_handler(int sig) {
    printf("Caught signal %d\n", sig);
}

install_handler(SIGUSR1, my_handler);
send_signal_to_self(SIGUSR1);

block_signal(SIGUSR2);
restore_default_handler(SIGUSR1);
```

## Constraints

- Use sigaction for signal handling
- Follow async-signal-safe practices
- Handle signal masking correctly
- Support common signals (SIGUSR1, SIGUSR2, SIGINT, etc.)
- Properly restore handlers

## Testing

```bash
make test
```

## Hints

- Use sigaction(), not signal()
- Use sigprocmask() for blocking
- Use kill(getpid(), sig) to send signals
- Be careful with async-signal-safety
- Only use async-signal-safe functions in handlers

## Learning Objectives

- Unix signal handling
- Signal masks and blocking
- Async-signal-safe programming
- Process control
- Signal disposition

