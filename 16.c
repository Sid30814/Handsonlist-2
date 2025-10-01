/*
============================================================================
Name : 16.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to send and receive data from parent to child vice versa. Use two way
communication.
Date: 2 Sept 2025
============================================================================
*/
 #include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    int fd1[2], fd2[2];
    pipe(fd1); // parent -> child
    pipe(fd2); // child -> parent

    if (fork()) { // parent
        char buf[20];

        write(fd1[1], "hello child", 12);
        read(fd2[0], buf, sizeof(buf));
        buf[sizeof(buf)-1] = '\0';
        printf("parent got: %s\n", buf);

        close(fd1[0]); close(fd1[1]);
        close(fd2[0]); close(fd2[1]);
    } else { // child
        char buf[20];

        read(fd1[0], buf, sizeof(buf));
        buf[sizeof(buf)-1] = '\0';
        printf("child got: %s\n", buf);

        write(fd2[1], "hello parent", 13);

        close(fd1[0]); close(fd1[1]);
        close(fd2[0]); close(fd2[1]);
    }

    return 0;
}
/*
output-----------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 16.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
child got: hello child
parent got: hello parent

*/
