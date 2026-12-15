#include <stdio.h>
#include <stdlib.h>
#include <string.h>     // strtok, strcmp, strcspn
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    char line[256];

    while (1) 
    {
        printf("minish> ");
        fflush(stdout);                          // (A)

        if (fgets(line, sizeof line, stdin) == NULL)   // (B)
            break;

        line[strcspn(line, "\n")] = '\0';        // (C)

        // (D) split the line into words
        char *args[32];
        int n = 0;
        char *word = strtok(line, " ");
        while (word != NULL && n < 31) {
            args[n++] = word;
            word = strtok(NULL, " ");
        }
        args[n] = NULL;                          // end the list with NULL

        if (n == 0) continue;                    // empty line → ask again
        if (strcmp(args[0], "exit") == 0) break; // typing "exit" quits

        if(strcmp(args[0],"cd") == 0)
        {
            int stat = chdir(args[1]);
            if (stat != 0)
            {
                perror("cd");
            }
            printf("chdir status %d\n", stat);
            continue;
        } 

        // TODO: fork / exec / wait, the same as run1.c, using this args
        pid_t r = fork();

        if(r == 0)
        {
            execvp(args[0] , args);

            perror("exec failed");
            exit(1);
        }

        int status;
        waitpid(r,&status,0);
        printf("the exit code of process is %d\n" , WEXITSTATUS(status));
    }
    printf("bye!\n");
    return 0;
}