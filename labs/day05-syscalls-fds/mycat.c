#include <fcntl.h>      // open
#include <unistd.h>     // read, write, close
#include <stdio.h>      // only for perror

int main(int argc, char *argv[]) 
{
    #ifndef BUFSIZE
    #define BUFSIZE 4096
    #endif
    
    char buf[BUFSIZE];

    int fd;

    if(argc == 1)
    {
        fd = 0;
    }
    else
    {
        fd = open(argv[1], O_RDONLY);
    }

    if (fd < 0) {
        perror(argv[1]);
        return 1;
    }

    while (1) 
    {
        // TODO 1: read up to sizeof buf bytes from fd into buf.
        //         Save how many bytes you got in a variable n.
        ssize_t n = read(fd , buf , sizeof(buf));

        // TODO 2: if n == 0 → end of file → break.
        //         if n < 0  → error → perror("read") and break.
        if(n == 0)
        {
            break;
        }
        if(n < 0)
        {
            perror("read");
            break;
        }

        // TODO 3: write those n bytes to fd 1 (the screen).
        write(1 , buf , n);
    }

    close(fd);
    return 0;
}