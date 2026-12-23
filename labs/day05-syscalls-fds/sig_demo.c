#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

volatile sig_atomic_t stop = 0;      // the sticky note

void on_ctrl_c(int sig) 
{
    (void)sig;                       // we don't use 'sig'; this silences the warning
    // TODO 1: set the sticky note (and NOTHING else, no printf!)
    stop = 1;
}

int main(void) 
{
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);       // start with everything zeroed
    sa.sa_handler = on_ctrl_c;       // "on SIGINT, call on_ctrl_c instead of dying"
    sigaction(SIGINT, &sa, NULL);

    if (sigaction(SIGKILL, &sa, NULL) == -1)
        perror("sigaction SIGKILL");

    int count = 0;
    while (stop != 1) {
        printf("working... %d\n", count++);
        sleep(1);
    }
    printf("\nGot Ctrl+C: saving work, cleaning up... bye!\n");
    return 0;
}