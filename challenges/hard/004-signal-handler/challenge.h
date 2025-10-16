#ifndef CHALLENGE_H
#define CHALLENGE_H

int install_handler(int signum, void (*handler)(int));
int block_signal(int signum);
int unblock_signal(int signum);
int send_signal_to_self(int signum);
int is_signal_pending(int signum);
int restore_default_handler(int signum);

#endif // CHALLENGE_H

