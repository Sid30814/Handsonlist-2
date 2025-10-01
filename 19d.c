/*
============================================================================
Name : 19d.c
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
#include <fcntl.h>
#include <stdio.h>

int main() {
    if (mknod("mknod_fifo_19d", S_IFIFO | 0666, 0) == -1) {
        perror("mknod failed");
    } else {
        printf("FIFO created with mknod\n");
    }
    return 0;
}
/*
output-------------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 19d.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
FIFO created with mknod
*/
