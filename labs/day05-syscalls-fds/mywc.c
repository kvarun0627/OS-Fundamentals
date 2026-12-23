#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>      // perror, and printf for the final result only

int main(int argc, char *argv[]) 
{
    char buf[4096];
    int fd = (argc == 1) ? 0 : open(argv[1], O_RDONLY);   // same idea as your mycat
    if (fd < 0) { perror(argv[1]); return 1; }

    long lines = 0, words = 0, bytes = 0;
    int in_word = 0;

    while (1) {
        ssize_t n = read(fd, buf, sizeof buf);
        if (n == 0) break;
        if (n < 0) { perror("read"); break; }

        bytes += n;
        for (ssize_t i = 0; i < n; i++) {
            char c = buf[i];
            // TODO 1: if c is '\n', count a line
            if(c == '\n')
            {
                lines++;
                in_word = 0;
            }
            else if(c == '\t' || c == ' ')
            {
                in_word = 0;
            }
            else
            {
                if(in_word == 0)
                {
                    words++;
                }
                in_word++;
            }
            // TODO 2: if c is a space, '\n' or '\t' → you're no longer in a word
            //         else, if you were NOT in a word → a new word starts: count it,
            //         and remember you're now in a word
        }
    }
    printf("%ld %ld %ld\n", lines, words, bytes);
    if (fd != 0) close(fd);
    return 0;
}