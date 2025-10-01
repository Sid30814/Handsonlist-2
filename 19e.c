/*
============================================================================
Name : 19e.c
Author : Siddhesh Sandeep Mahajan
Description : Create a FIFO file by
a. mknod command
b. mkfifo command
c. use strace command to find out, which command (mknod or mkfifo) is better.
d. mknod system call
e. mkfifo library function
Date: 1st Oct 2025
============================================================================
*/


#include <sys/types.h>
#include <sys/stat.h>
#include <stdio.h>

int main() {
    if (mkfifo("mkfifo_fifo_19e", 0666) == -1) {
        perror("mkfifo failed");
    } else {
        printf("FIFO created with mkfifo\n");
    }
    return 0;
}
/*
output----------------------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 19e.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
FIFO created with mkfifo
*/
