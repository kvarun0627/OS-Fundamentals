/*
 * mysh: a small Unix shell.
 *
 * Suggested structure (split into files as it grows):
 *   lexer.c   - split a line into tokens: words, |, <, >, >>, &
 *   parser.c  - tokens -> pipeline of commands, each with argv + redirections
 *   exec.c    - fork / pipe / dup2 / execvp / waitpid
 *   jobs.c    - job table, process groups (setpgid, tcsetpgrp), fg/bg
 *   builtins.c- cd, exit, jobs, fg, bg
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

int main(void)
{
    char *line = NULL;
    size_t cap = 0;
    int interactive = isatty(STDIN_FILENO);

    for (;;) {
        if (interactive) {
            printf("mysh> ");
            fflush(stdout);
        }

        ssize_t n = getline(&line, &cap, stdin);
        if (n < 0)
            break; /* EOF (Ctrl-D) */
        if (n > 0 && line[n - 1] == '\n')
            line[n - 1] = '\0';
        if (line[0] == '\0')
            continue;

        /* TODO: tokenize -> parse -> builtins or fork/exec pipeline */
        fprintf(stderr, "mysh: not implemented yet: %s\n", line);
    }

    free(line);
    if (interactive)
        putchar('\n');
    return 0;
}
