/*
============================================================================
Name : 22.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to wait for data to be written into FIFO within 10 seconds, use select
system call with FIFO.
Date: 1 Oct 2025
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/select.h>
#include <sys/stat.h>

int main() {
    mkfifo("myfifo", 0666);

    int fd = open("myfifo", O_RDONLY | O_NONBLOCK);
    if (fd < 0) {
        perror("open");
        exit(1);
    }

    fd_set readfds;
    struct timeval tv;

    FD_ZERO(&readfds);
    FD_SET(fd, &readfds);

    tv.tv_sec = 10; // wait up to 10s
    tv.tv_usec = 0;

    printf("Waiting for data on FIFO fir 10s..\n");

    int ret = select(fd + 1, &readfds, NULL, NULL, &tv);
    if (ret > 0 && FD_ISSET(fd, &readfds)) {
        char buf[100];
        int n = read(fd, buf, sizeof(buf));
        buf[n] = '\0';
        printf("Received: %s\n", buf);
    } else if (ret == 0) {
        printf("Time over No data received in 10 seconds.\n");
    } else {
        perror("select");
    }

    close(fd);
    unlink("myfifo");
    return 0;
}
/*output--------------------------------
terminal 1
  siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 22.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Waiting for data on FIFO fir 10s..
Received: Hello fifo

terminal 2
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ echo "Hello fifo" > myfifo

terminal 1 if failed 
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Waiting for data on FIFO fir 10s..
Time over No data received in 10 seconds.

*/
