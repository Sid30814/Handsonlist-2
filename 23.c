/*
============================================================================
Name : 23.c
Author : Siddhesh Sandeep Mahajan
Description : Write a program to print the maximum number of files can be opened within a process and
size of a pipe (circular buffer).
Date: 1 Oct 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/resource.h>
#include <fcntl.h>
#define F_GETPIPE_SZ 1032
int main() {
    // Max number of files
    struct rlimit rl;
    if (getrlimit(RLIMIT_NOFILE, &rl) == -1) {
        perror("getrlimit");
        exit(1);
    }
    printf("Maximum open files per process: %ld\n", rl.rlim_cur);
 // Pipe size
  int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe");
        exit(1);
    }
    int pipe_size = fcntl(fd[0], F_GETPIPE_SZ);
    if (pipe_size == -1) {
        perror("fcntl");
        exit(1); }
    printf("Pipe size ie circular buffer is  %d bytes\n", pipe_size);
    close(fd[0]);
    close(fd[1]);

    return 0;
}
/*
output--------------------------------------------------------------
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ cc 23.c
siddhesh-mahajan@siddhesh-mahajan-Vivobook-ASUSLaptop-X1605VA-X1605VA:~/Handsonlist-2$ ./a.out
Maximum open files per process: 1024
Pipe size ie circular buffer is  65536 bytes
*/
