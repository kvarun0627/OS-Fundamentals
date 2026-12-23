#include <fcntl.h>
#include <unistd.h>
#include <string.h>     // strcmp
#include <stdio.h>      // perror

int main(int argc, char *argv[]) {
    // Usage:  ./mytee file      (overwrite)
    //         ./mytee -a file   (append)
    int append = 0;
    char *path;

    // TODO 1: if argc == 3 and argv[1] is "-a" → append = 1, path = argv[2]
    //         else if argc == 2 → path = argv[1]
    //         else → print a usage error with perror or write, and return 1
    if(argc == 3 && strcmp("-a",argv[1]) == 0)
    {
        append = 1;
        path = argv[2];
    }
    else if(argc == 2)
    {
        path = argv[1];
    }
    else {
        write(2, "usage: mytee [-a] file\n", 23);   // fd 2 = stderr, the error screen
        return 1;
    }
    int flags = O_WRONLY | O_CREAT | (append ? O_APPEND : O_TRUNC);
    ssize_t fd = open(path, flags, 0644);
    if (fd < 0) { perror(path); return 1; }

    char buf[4096];
    while (1) 
    {
        // TODO 2: read from fd 0 (stdin) into buf
        //         stop on 0, perror and stop on < 0
        ssize_t n = read(0,buf,sizeof(buf));

        if(n == 0)
        {
            break;
        }
        if(n < 0)
        {
            perror("error");
            break ;
        }

        write(1,buf,n);
        write(fd,buf,n);
        // TODO 3: write the n bytes to fd 1 (screen) AND to out (the file)
    }

    close(fd);
    return 0;
}