#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();
    if (pid == 0) {
        printf("child %d: about to crash\n", getpid());
        fflush(stdout);
        int *p = NULL;
        *p = 42;                 // segfault!
        exit(0);                 // never reached
    }

    printf("parent: child is %d, sleeping 20s before waitpid...\n", pid);
    sleep(20);                   // child is dead but uncollected → zombie

    int status;
    waitpid(pid, &status, 0);

    if (WIFEXITED(status)) {
        printf("child exited with code %d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf("child killed by signal %d\n", WTERMSIG(status));
    }
    return 0;
}