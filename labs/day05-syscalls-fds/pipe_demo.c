#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) 
{
    int fds[2];
    if (pipe(fds) < 0) { perror("pipe"); return 1; }

    pid_t left = fork();
    if (left == 0) 
    {
        // LEFT child → becomes "ls". Its stdout (fd 1) must go INTO the tube.
        dup2(fds[1], 1);          // fd 1 = the tube's write end
        close(fds[0]);            // close the original tickets (fd 1 still holds the tube)
        close(fds[1]);
        char *args[] = {"ls", NULL};
        execvp("ls", args);
        perror("exec ls");
        exit(1);
    }

    pid_t right = fork();
    if (right == 0) 
    {
        // RIGHT child → becomes "wc -l". Its stdin (fd 0) must come FROM the tube.
        // TODO 1: rewire fd 0 to the tube's read end (dup2)
        dup2(fds[0],0);
        close(fds[0]);
        close(fds[1]);
        // TODO 2: close both original pipe fds
        // TODO 3: exec "wc" with args {"wc", "-l", NULL}; perror + exit(1) if it fails
        // char *args[] = {"wc", "-l", NULL};
        // execvp("wc", args);
        char *args[] = {"ls", "-l", "/proc/self/fd", NULL};
        execvp("ls", args);
        perror("exec ls");
        exit(1);       
    }

    // PARENT: doesn't use the tube itself
    // TODO 4: close both pipe fds
    // TODO 5: wait for both children (left and right)
    int leftStatus,rightStatus;
    close(fds[0]);            // close the original tickets (fd 1 still holds the tube)
    close(fds[1]);
    waitpid(left , &leftStatus , 0);
    waitpid(right , &rightStatus , 0);
    printf("parent: both children done\n");
    return 0;
}